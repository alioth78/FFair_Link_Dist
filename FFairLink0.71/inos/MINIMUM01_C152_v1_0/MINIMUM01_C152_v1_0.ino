/*
  FFair_Link minimum tutorial
  ---------------------------
  This is a very small example showing how an Arduino can talk to FFair_Link.

  FFair_Link -> Arduino:
    BUS=0 / BUS=12.5 / etc.   Master bus voltage from the simulator.
                              The built-in LED turns on when BUS is greater than 0.

  Arduino -> FFair_Link:
    PB=0 / PB=1               Parking brake switch on pin 2.

  This example has no handshake. The device JSON uses an empty handshake.
  You must find the COM port used by your Arduino and select it in FFair_Link.
*/

const int PARKING_BRAKE_PIN = 2;
const int LED_PIN = LED_BUILTIN;

// Values remembered by the Arduino.
int lastParkingBrake = -1;
float masterBusValue = 0;

String line = "";

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(PARKING_BRAKE_PIN, INPUT_PULLUP);
  Serial.begin(115200);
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
  if (parkingBrake != lastParkingBrake) {
    lastParkingBrake = parkingBrake;
    Serial.print("PB=");
    Serial.println(parkingBrake);
    delay(5);	// Simple debounce delay for the minimum tutorial.
  }
}

void readData() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      processLine(line);
      line = "";
    } else {
      line += c;
    }
  }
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
