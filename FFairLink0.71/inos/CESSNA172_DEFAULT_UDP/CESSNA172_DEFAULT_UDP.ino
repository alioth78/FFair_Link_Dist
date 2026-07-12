/*
  FFair_Link Cessna 172 Default UDP tutorial device
  ------------------------------------------------
  Device ID: CESSNA172UDP
  Handshake: FFAIRLINK:CESSNA172UDP

  PC -> Arduino:
    RPM=2300*XX       engine RPM, for a servo
    FLAP=0.333*XX     flap position, normalized 0.000 to 1.000
    BUS=1*XX          master bus LED on/off
    STALL=0*XX        stall warning LED on/off

    The checksum is optional for compatibility. If *XX exists, CRC8 must be valid.
    UDP packets can contain one or more lines. Lines can contain up to 4 values:
      KEY=value=value2=value3=value4*XX

  Arduino -> PC:
    T=0..100*XX    throttle pot, percent
    PB=0/1*XX      parking brake switch
    FU=1*XX        flap up push button, sent once per press
    FD=1*XX        flap down push button, sent once per press
*/

#include <SPI.h>
#include <Ethernet.h>
#include <EthernetUdp.h>
#include <Servo.h>

// ============================================================
// CONFIGURATION
// Change these values to match your board, network and wiring.
// ============================================================

const char* DEVICE_ID = "CESSNA172UDP";
const char* HANDSHAKE_RESPONSE = "FFAIRLINK:CESSNA172UDP;ID=CESSNA172UDP;VERSION=1.0;TRANSPORT=UDP";

// Change this MAC if you run several Ethernet shields on the same network.
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0x72 };

// Used only if DHCP does not provide an address.
IPAddress STATIC_IP(192, 168, 1, 177);
IPAddress DNS_IP(192, 168, 1, 1);
IPAddress GATEWAY(192, 168, 1, 1);
IPAddress SUBNET(255, 255, 255, 0);

const unsigned int UDP_PORT = 49000;

const int RPM_SERVO_PIN = 6;
const int FLAP_SERVO_PIN = 7;
const int BUS_LED_PIN = 22;
const int STALL_LED_PIN = 23;

const int THROTTLE_POT_PIN = A8;
const int PARKING_BRAKE_PIN = 24;
const int FLAP_UP_BUTTON_PIN = 25;
const int FLAP_DOWN_BUTTON_PIN = 26;

// Transfer control for Arduino -> FFair_Link messages.
// minChange: send only if the value changed at least this much.
// minIntervalMs: never send this signal faster than this.
// heartbeatMs: resend unchanged value after this time. Use 0 to disable heartbeat.
const int THROTTLE_MIN_CHANGE = 1;
const unsigned long THROTTLE_MIN_INTERVAL_MS = 100;
const unsigned long THROTTLE_HEARTBEAT_MS = 2000;

const int PARKING_BRAKE_MIN_CHANGE = 1;
const unsigned long PARKING_BRAKE_MIN_INTERVAL_MS = 100;
const unsigned long PARKING_BRAKE_HEARTBEAT_MS = 0;

const unsigned long BUTTON_MIN_INTERVAL_MS = 100;

// Smooth servo movement.
// Lower interval or higher step = faster movement.
const int SERVO_STEP_DEGREES = 1;
const unsigned long SERVO_STEP_INTERVAL_MS = 25;

const size_t RX_BUFFER_SIZE = 128;
const bool DEBUG_UDP_SERIAL = true;

// ============================================================
// INTERNAL STATE
// Values stored here are updated by UDP input or by hardware.
// ============================================================

EthernetUDP Udp;
Servo rpmServo;
Servo flapServo;

char rxBuffer[RX_BUFFER_SIZE];
size_t rxLength = 0;

IPAddress ffairLinkIp;
unsigned int ffairLinkPort = 0;
bool ffairLinkEndpointKnown = false;

double simRpm = 0;
double simFlap01 = 0;
bool simBusOn = false;
bool simStallOn = false;

int rpmServoAngle = 0;
int rpmServoTargetAngle = 0;
int flapServoAngle = 0;
int flapServoTargetAngle = 0;
unsigned long lastServoMoveMs = 0;

struct TransferState {
  int lastValue;
  unsigned long lastSentMs;
  bool hasSent;
};

TransferState throttleTransfer = {0, 0, false};
TransferState parkingBrakeTransfer = {0, 0, false};
bool lastFlapUpPressed = false;
bool lastFlapDownPressed = false;
unsigned long lastFlapUpSentMs = 0;
unsigned long lastFlapDownSentMs = 0;

// ============================================================
// SETUP
// Runs once when the board starts.
// ============================================================

void setup() {
  pinMode(BUS_LED_PIN, OUTPUT);
  pinMode(STALL_LED_PIN, OUTPUT);
  pinMode(PARKING_BRAKE_PIN, INPUT_PULLUP);
  pinMode(FLAP_UP_BUTTON_PIN, INPUT_PULLUP);
  pinMode(FLAP_DOWN_BUTTON_PIN, INPUT_PULLUP);

  // Required for Mega SPI master mode.
#if defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__)
  pinMode(53, OUTPUT);
#endif

  rpmServo.attach(RPM_SERVO_PIN);
  flapServo.attach(FLAP_SERVO_PIN);
  rpmServo.write(rpmServoAngle);
  flapServo.write(flapServoAngle);

  Serial.begin(115200);
  Serial.println("FFair_Link Cessna 172 Default UDP tutorial");

  if (Ethernet.begin(mac) == 0) {
    Serial.println("DHCP failed, using static IP");
    Ethernet.begin(mac, STATIC_IP, DNS_IP, GATEWAY, SUBNET);
  }

  delay(1000);

  if (Ethernet.hardwareStatus() == EthernetNoHardware) {
    Serial.println("Ethernet shield not found");
    while (true) {
      digitalWrite(BUS_LED_PIN, !digitalRead(BUS_LED_PIN));
      delay(200);
    }
  }

  if (Ethernet.linkStatus() == LinkOFF) {
    Serial.println("Ethernet cable not connected");
  }

  Udp.begin(UDP_PORT);

  Serial.print("IP: ");
  Serial.println(Ethernet.localIP());
  Serial.print("UDP port: ");
  Serial.println(UDP_PORT);
  Serial.print("Handshake: ");
  Serial.println(HANDSHAKE_RESPONSE);
}

// ============================================================
// LOOP
// Runs forever.
// 1) Receive values from FFair_Link.
// 2) Apply received values to Arduino outputs.
// 3) Send physical controls to FFair_Link.
// ============================================================

void loop() {
  // 1) Receive values from FFair_Link.
  readUdpLines();

  // 2) Apply received values -> move servos and LEDs.
  updateServoTargetsFromSim();
  moveServosSmoothly();

  if (simBusOn) {
    digitalWrite(BUS_LED_PIN, HIGH);
  } else {
    digitalWrite(BUS_LED_PIN, LOW);
  }

  if (simStallOn) {
    digitalWrite(STALL_LED_PIN, HIGH);
  } else {
    digitalWrite(STALL_LED_PIN, LOW);
  }

  // 3) Send physical controls -> FFair_Link.
  sendInputsIfChanged();
}

// ============================================================
// SEND PHYSICAL CONTROLS TO FFAIR_LINK
// Potentiometer and switches are read here.
// ============================================================

void sendInputsIfChanged() {
  if (!ffairLinkEndpointKnown) return;

  int throttlePercent = map(analogRead(THROTTLE_POT_PIN), 0, 1023, 0, 100);
  sendIntIfDue("T", throttlePercent, throttleTransfer, THROTTLE_MIN_CHANGE, THROTTLE_MIN_INTERVAL_MS, THROTTLE_HEARTBEAT_MS);

  int parkingBrake = digitalRead(PARKING_BRAKE_PIN) == LOW ? 1 : 0;
  sendIntIfDue("PB", parkingBrake, parkingBrakeTransfer, PARKING_BRAKE_MIN_CHANGE, PARKING_BRAKE_MIN_INTERVAL_MS, PARKING_BRAKE_HEARTBEAT_MS);

  bool flapUpPressed = digitalRead(FLAP_UP_BUTTON_PIN) == LOW;
  if (flapUpPressed && !lastFlapUpPressed && timePassed(lastFlapUpSentMs, BUTTON_MIN_INTERVAL_MS)) {
    lastFlapUpSentMs = millis();
    sendLineWithCrc("FU=1");
  }

  bool flapDownPressed = digitalRead(FLAP_DOWN_BUTTON_PIN) == LOW;
  if (flapDownPressed && !lastFlapDownPressed && timePassed(lastFlapDownSentMs, BUTTON_MIN_INTERVAL_MS)) {
    lastFlapDownSentMs = millis();
    sendLineWithCrc("FD=1");
  }

  lastFlapUpPressed = flapUpPressed;
  lastFlapDownPressed = flapDownPressed;
}

// ============================================================
// SMOOTH SERVO MOVEMENT
// Converts sim values to target angles and moves one step at a time.
// ============================================================

void updateServoTargetsFromSim() {
  if (simRpm >= 0) {
    rpmServoTargetAngle = map((long)constrain(simRpm, 0, 3000), 0, 3000, 0, 180);
  }

  if (simFlap01 >= 0 && simFlap01 <= 1) {
    flapServoTargetAngle = (int)round(simFlap01 * 180.0);
  }
}

void moveServosSmoothly() {
  if (!timePassed(lastServoMoveMs, SERVO_STEP_INTERVAL_MS)) return;
  lastServoMoveMs = millis();

  rpmServoAngle = nextServoAngle(rpmServoAngle, rpmServoTargetAngle);
  flapServoAngle = nextServoAngle(flapServoAngle, flapServoTargetAngle);

  rpmServo.write(rpmServoAngle);
  flapServo.write(flapServoAngle);
}

int nextServoAngle(int currentAngle, int targetAngle) {
  targetAngle = constrain(targetAngle, 0, 180);
  if (currentAngle == targetAngle) return currentAngle;

  if (targetAngle > currentAngle) {
    currentAngle += SERVO_STEP_DEGREES;
    if (currentAngle > targetAngle) currentAngle = targetAngle;
  } else {
    currentAngle -= SERVO_STEP_DEGREES;
    if (currentAngle < targetAngle) currentAngle = targetAngle;
  }

  return currentAngle;
}

// ============================================================
// PROCESS ONE RECEIVED LINE
// Examples:
//   RPM=2300
//   FLAP=0.500*2A
//   BUS=1
//   KEY=value=value2=value3=value4*XX
// ============================================================

void processLine(char* line) {
  debugPrint("RX line: ", line);

  if (isHandshakeRequest(line)) {
    debugPrint("RX handshake: ", line);
    sendHandshakeResponse();
    return;
  }

  if (!validateAndRemoveChecksum(line)) {
    debugPrint("RX CRC failed: ", line);
    return;
  }

  char* key = NULL;
  char* valueText = NULL;
  char* value2Text = NULL;
  char* value3Text = NULL;
  char* value4Text = NULL;
  if (!parseKeyAndValues(line, &key, &valueText, &value2Text, &value3Text, &value4Text)) {
    debugPrint("RX parse ignored: ", line);
    return;
  }

  double value = atof(valueText);
  double value2 = value2Text != NULL ? atof(value2Text) : 0;
  double value3 = value3Text != NULL ? atof(value3Text) : 0;
  double value4 = value4Text != NULL ? atof(value4Text) : 0;

  (void)value2;
  (void)value3;
  (void)value4;

  if (equalsIgnoreCase(key, "RPM")) {
    simRpm = value;
  }

  if (equalsIgnoreCase(key, "FLAP")) {
    simFlap01 = constrain(value, 0, 1);
  }

  if (equalsIgnoreCase(key, "BUS")) {
    simBusOn = value >= 0.5;
  }

  if (equalsIgnoreCase(key, "STALL")) {
    simStallOn = value >= 0.5;
  }

  // Add here any other messages you want to receive from FFair_Link.
}

// ============================================================
// UDP AND PROTOCOL HELPERS
// Reads complete lines from UDP packets, validates optional CRC8,
// accepts comma decimals, parses up to 4 values, and compares text.
// ============================================================

void sendIntIfDue(const char* key, int value, TransferState& state, int minChange, unsigned long minIntervalMs, unsigned long heartbeatMs) {
  unsigned long now = millis();
  if (state.hasSent && !timePassed(state.lastSentMs, minIntervalMs)) return;

  bool changedEnough = !state.hasSent || abs(value - state.lastValue) >= minChange;
  bool heartbeatDue = state.hasSent && heartbeatMs > 0 && timePassed(state.lastSentMs, heartbeatMs);
  if (!changedEnough && !heartbeatDue) return;

  state.lastValue = value;
  state.lastSentMs = now;
  state.hasSent = true;

  char payload[24];
  snprintf(payload, sizeof(payload), "%s=%d", key, value);
  sendLineWithCrc(payload);
}

void sendLineWithCrc(const char* payload) {
  if (!ffairLinkEndpointKnown) return;

  byte crc = crc8(payload);
  char message[40];
  snprintf(message, sizeof(message), "%s*%02X", payload, crc);

  Udp.beginPacket(ffairLinkIp, ffairLinkPort);
  Udp.println(message);
  Udp.endPacket();

  debugPrint("TX line: ", message);
}

void sendHandshakeResponse() {
  if (!ffairLinkEndpointKnown) return;

  Udp.beginPacket(ffairLinkIp, ffairLinkPort);
  Udp.println(HANDSHAKE_RESPONSE);
  Udp.endPacket();

  debugPrint("TX handshake: ", HANDSHAKE_RESPONSE);
}

bool timePassed(unsigned long previousMs, unsigned long intervalMs) {
  return millis() - previousMs >= intervalMs;
}

bool isHandshakeRequest(char* line) {
  trimInPlace(line);
  return equalsIgnoreCase(line, "HELLO?") ||
         equalsIgnoreCase(line, "FFAIRLINK") ||
         equalsIgnoreCase(line, "FFAIRLINK:CESSNA172UDP") ||
         startsWithIgnoreCase(line, "FFAIRLINK:CESSNA172UDP;");
}

void readUdpLines() {
  int packetSize = Udp.parsePacket();
  if (packetSize <= 0) return;

  ffairLinkIp = Udp.remoteIP();
  ffairLinkPort = Udp.remotePort();
  ffairLinkEndpointKnown = true;

  if (DEBUG_UDP_SERIAL) {
    Serial.print("RX packet from ");
    Serial.print(ffairLinkIp);
    Serial.print(":");
    Serial.print(ffairLinkPort);
    Serial.print(" bytes=");
    Serial.println(packetSize);
  }

  while (packetSize-- > 0) {
    char c = (char)Udp.read();
    if (c == '\n' || c == '\r') {
      finishLine();
      continue;
    }

    if (rxLength < RX_BUFFER_SIZE - 1) {
      rxBuffer[rxLength++] = c;
    } else {
      rxLength = 0;
    }
  }

  finishLine();
}

void finishLine() {
  if (rxLength == 0) return;
  rxBuffer[rxLength] = '\0';
  rxLength = 0;
  trimInPlace(rxBuffer);
  if (rxBuffer[0] != '\0') processLine(rxBuffer);
}

bool validateAndRemoveChecksum(char* line) {
  char* star = strrchr(line, '*');
  if (star == NULL) return true;  // Legacy/simple protocol without checksum.

  char* crcText = star + 1;
  trimInPlace(crcText);
  if (strlen(crcText) != 2 || !isHexDigit(crcText[0]) || !isHexDigit(crcText[1])) {
    return false;
  }

  byte receivedCrc = (hexValue(crcText[0]) << 4) | hexValue(crcText[1]);
  *star = '\0';
  trimInPlace(line);
  return crc8(line) == receivedCrc;
}

bool parseKeyAndValues(char* line, char** key, char** value, char** value2, char** value3, char** value4) {
  *key = strtok(line, "=");
  *value = strtok(NULL, "=");
  *value2 = strtok(NULL, "=");
  *value3 = strtok(NULL, "=");
  *value4 = strtok(NULL, "=");

  if (*key == NULL || *value == NULL) return false;

  trimInPlace(*key);
  trimAndNormalizeValue(*value);
  if (*value2 != NULL) trimAndNormalizeValue(*value2);
  if (*value3 != NULL) trimAndNormalizeValue(*value3);
  if (*value4 != NULL) trimAndNormalizeValue(*value4);

  return (*key)[0] != '\0' && (*value)[0] != '\0';
}

void trimAndNormalizeValue(char* text) {
  trimInPlace(text);
  normalizeDecimalSeparator(text);
}

byte crc8(const char* text) {
  byte crc = 0;
  while (*text != '\0') {
    crc ^= (byte)*text++;
    for (byte bit = 0; bit < 8; bit++) {
      crc = (crc & 0x80) ? (byte)((crc << 1) ^ 0x07) : (byte)(crc << 1);
    }
  }
  return crc;
}

bool isHexDigit(char c) {
  return (c >= '0' && c <= '9') ||
         (c >= 'a' && c <= 'f') ||
         (c >= 'A' && c <= 'F');
}

byte hexValue(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return 0;
}

void normalizeDecimalSeparator(char* text) {
  for (size_t i = 0; text[i] != '\0'; i++) if (text[i] == ',') text[i] = '.';
}

void trimInPlace(char* text) {
  char* start = text;
  while (*start == ' ' || *start == '\t') start++;
  if (start != text) memmove(text, start, strlen(start) + 1);
  size_t length = strlen(text);
  while (length > 0 && (text[length - 1] == ' ' || text[length - 1] == '\t')) text[--length] = '\0';
}

bool equalsIgnoreCase(const char* left, const char* right) {
  while (*left != '\0' && *right != '\0') {
    char a = *left;
    char b = *right;
    if (a >= 'a' && a <= 'z') a = a - 'a' + 'A';
    if (b >= 'a' && b <= 'z') b = b - 'a' + 'A';
    if (a != b) return false;
    left++;
    right++;
  }
  return *left == '\0' && *right == '\0';
}

bool startsWithIgnoreCase(const char* text, const char* prefix) {
  while (*prefix != '\0') {
    char a = *text;
    char b = *prefix;
    if (a >= 'a' && a <= 'z') a = a - 'a' + 'A';
    if (b >= 'a' && b <= 'z') b = b - 'a' + 'A';
    if (a != b) return false;
    text++;
    prefix++;
  }
  return true;
}

void debugPrint(const char* label, const char* text) {
  if (!DEBUG_UDP_SERIAL) return;
  Serial.print(label);
  Serial.println(text);
}
