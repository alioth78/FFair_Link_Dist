/*
  FFair_Link minimum UDP tutorial
  --------------------------------
  This is the UDP/Ethernet version of MINIMUM01_C152_v1_0.

  FFair_Link -> Arduino:
    BUS=0 / BUS=12.5 / etc.   Master bus voltage from the simulator.
                              The built-in LED turns on when BUS is greater than 0.

  Arduino -> FFair_Link:
    PB=0 / PB=1               Parking brake switch on pin 2.

  This example has no handshake. The device JSON uses an empty handshake.
  In FFair_Link, choose UDP and set the Arduino IP and UDP port below.
*/

#include <SPI.h>
#include <Ethernet.h>
#include <EthernetUdp.h>

const int PARKING_BRAKE_PIN = 7;
const int LED_PIN = LED_BUILTIN;

// Change this MAC if you run several Ethernet shields on the same network.
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0x01 };

// Used only if DHCP does not provide an address.
IPAddress STATIC_IP(192, 168, 1, 177);
IPAddress DNS_IP(192, 168, 1, 1);
IPAddress GATEWAY(192, 168, 1, 1);
IPAddress SUBNET(255, 255, 255, 0);

const unsigned int UDP_PORT = 49000;
const int PACKET_BUFFER_SIZE = 96;

EthernetUDP Udp;
char packetBuffer[PACKET_BUFFER_SIZE];

// Values remembered by the Arduino.
int lastParkingBrake = -1;
float masterBusValue = 0;

IPAddress ffairLinkIp;
unsigned int ffairLinkPort = 0;
bool ffairLinkEndpointKnown = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(PARKING_BRAKE_PIN, INPUT_PULLUP);

  // Required for Mega SPI master mode.
#if defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__)
  pinMode(53, OUTPUT);
#endif

  Serial.begin(115200);
  Serial.println("FFair_Link minimum UDP tutorial");

  if (Ethernet.begin(mac) == 0) {
    Serial.println("DHCP failed, using static IP");
    Ethernet.begin(mac, STATIC_IP, DNS_IP, GATEWAY, SUBNET);
  }

  delay(1000);

  if (Ethernet.hardwareStatus() == EthernetNoHardware) {
    Serial.println("Ethernet shield not found");
    while (true) {
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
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
}

void loop() {
  // 1) Read text received from FFair_Link.
  readData();

  // 2) Use received sim values to move Arduino outputs.
  if (masterBusValue > 0) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  // 3) Read physical controls and send text to FFair_Link.
  int parkingBrake = digitalRead(PARKING_BRAKE_PIN);
  if (ffairLinkEndpointKnown && parkingBrake != lastParkingBrake) {
    lastParkingBrake = parkingBrake;
    Udp.beginPacket(ffairLinkIp, ffairLinkPort);
    Udp.print("PB=");
    Udp.print(parkingBrake);
    Udp.endPacket();
    delay(5); // Simple debounce delay for the minimum tutorial.
  }
}

void readData() {
  int packetSize = Udp.parsePacket();
  if (packetSize <= 0) return;

  int length = Udp.read(packetBuffer, PACKET_BUFFER_SIZE - 1);
  if (length <= 0) return;

  packetBuffer[length] = '\0';

  ffairLinkIp = Udp.remoteIP();
  ffairLinkPort = Udp.remotePort();
  ffairLinkEndpointKnown = true;

  processLine(String(packetBuffer));
}

void processLine(String text) {
  text.trim();
  int separator = text.indexOf('=');
  if (separator < 0) return;

  // Split "BUS=12.5" into key="BUS" and value=12.5.
  String key = text.substring(0, separator);
  String valueText = text.substring(separator + 1);
  key.trim();
  valueText.trim();

  float value = valueText.toFloat();
  if (key == "BUS") {
    masterBusValue = value;
  }

  // Add here more received messages from FFair_Link.
}
