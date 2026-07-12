/*
  FFair_Link tutorial device
  --------------------------
  Device ID: TUTORIAL01
  Handshake: FFAIRLINK:TUTORIAL01

  PC -> Arduino:
    RPM=2300*XX       engine RPM, for a servo
    FLAP=0.333*XX     flap position, normalized 0.000 to 1.000
    BUS=1*XX          master bus LED on/off
    STALL=0*XX        stall warning LED on/off

    The checksum is optional for compatibility. If *XX exists, CRC8 must be valid.
    Lines can contain up to 4 values:
      KEY=value=value2=value3=value4*XX

  Arduino -> PC:
    T=0..100*XX    throttle pot, percent
    PB=0/1*XX      parking brake switch
    FU=1*XX        flap up push button, sent once per press
    FD=1*XX        flap down push button, sent once per press

  The serial reader accepts multiple lines received at once and decimal values.
*/

#include <Servo.h>

// ============================================================
// CONFIGURATION
// Change these values to match your board and wiring.
// ============================================================

const char* HANDSHAKE_RESPONSE = "FFAIRLINK:TUTORIAL01;ID=TUTORIAL01;VERSION=1.0";

const int RPM_SERVO_PIN = 9;
const int FLAP_SERVO_PIN = 10;
const int BUS_LED_PIN = 13;
const int STALL_LED_PIN = 12;

const int THROTTLE_POT_PIN = A0;
const int PARKING_BRAKE_PIN = 2;
const int FLAP_UP_BUTTON_PIN = 3;
const int FLAP_DOWN_BUTTON_PIN = 4;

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
const unsigned long SERVO_STEP_INTERVAL_MS = 50;

const size_t RX_BUFFER_SIZE = 96;

// ============================================================
// INTERNAL STATE
// Values stored here are updated by serial input or by hardware.
// ============================================================

Servo rpmServo;
Servo flapServo;

char rxBuffer[RX_BUFFER_SIZE];
size_t rxLength = 0;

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

  rpmServo.attach(RPM_SERVO_PIN);
  flapServo.attach(FLAP_SERVO_PIN);
  rpmServo.write(rpmServoAngle);
  flapServo.write(flapServoAngle);

  Serial.begin(115200);

  unsigned long startMs = millis();
  while (!Serial && millis() - startMs < 2000) {
    delay(10);
  }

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
  readSerialLines();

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
  if (isHandshakeRequest(line)) {
    Serial.println(HANDSHAKE_RESPONSE);
    return;
  }

  if (!validateAndRemoveChecksum(line)) {
    return;
  }

  char* key = NULL;
  char* valueText = NULL;
  char* value2Text = NULL;
  char* value3Text = NULL;
  char* value4Text = NULL;
  if (!parseKeyAndValues(line, &key, &valueText, &value2Text, &value3Text, &value4Text)) {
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
// SERIAL MAGIC
// This is where the serial magic happens.
// You do not need to understand or edit this for the tutorial.
// It reads complete lines, validates optional CRC8, accepts comma decimals,
// parses up to 4 values, and compares text.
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
  byte crc = crc8(payload);
  Serial.print(payload);
  Serial.print("*");
  if (crc < 16) Serial.print("0");
  Serial.println(crc, HEX);
}

bool timePassed(unsigned long previousMs, unsigned long intervalMs) {
  return millis() - previousMs >= intervalMs;
}

bool isHandshakeRequest(char* line) {
  trimInPlace(line);
  return equalsIgnoreCase(line, "HELLO?") ||
         equalsIgnoreCase(line, "FFAIRLINK") ||
         equalsIgnoreCase(line, "FFAIRLINK:TUTORIAL01") ||
         startsWithIgnoreCase(line, "FFAIRLINK:TUTORIAL01;");
}

void readSerialLines() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') { finishLine(); continue; }
    if (rxLength < RX_BUFFER_SIZE - 1) rxBuffer[rxLength++] = c;
    else rxLength = 0;
  }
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
