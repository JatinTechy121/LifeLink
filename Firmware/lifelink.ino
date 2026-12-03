// ESP32-S3 Hardware Serial 2 pins for Simcom A7672S
#define RXD2 16  // Connect to A7672S TX
#define TXD2 17  // Connect to A7672S RX

// Baud rate for Simcom A7672S
#define GSM_BAUD 115200

// Replace with real numbers locally before flashing (keep masked on GitHub)
const char* contacts[] = {
  "+91XXXXXXXXXX",
  "+91YYYYYYYYYY"
};
const int numContacts = sizeof(contacts) / sizeof(contacts[0]);

void flushGSMResponse() {
  while (Serial2.available()) {
    Serial.write(Serial2.read());
  }
}

void sendSOSToAll(String message) {
  Serial.println("\n[SOS] Sending emergency SMS...");
  Serial2.println("AT+CMGF=1"); // Set SMS to text mode
  delay(500);
  flushGSMResponse();

  for (int i = 0; i < numContacts; i++) {
    Serial.print("[SOS] Sending to contact ");
    Serial.println(i + 1);

    Serial2.print("AT+CMGS=\"");
    Serial2.print(contacts[i]);
    Serial2.println("\"");
    delay(500); // Wait for '>' prompt
    flushGSMResponse();

    Serial2.print(message);
    delay(100);
    Serial2.write(26); // Ctrl+Z to send SMS
    delay(4000);       // Wait for network confirmation before next SMS
    flushGSMResponse();
  }
  Serial.println("[SOS] All emergency alerts sent.");
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(GSM_BAUD, SERIAL_8N1, RXD2, TXD2);

  Serial.println("=========================================");
  Serial.println("LifeLink SOS & AT Command Tester Ready!");
  Serial.println("Type 'AT' to check module, or 'SOS' to send alert.");
  Serial.println("=========================================");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.equalsIgnoreCase("SOS")) {
      sendSOSToAll("EMERGENCY! LifeLink SOS triggered.");
    } else if (input.length() > 0) {
      Serial2.println(input);
    }
  }

  flushGSMResponse();
}
