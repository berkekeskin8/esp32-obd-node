#define RPM_PIN 34
#define TEMP_PIN 35
#define SPEED_PIN 32
#define WAIT_TIME 200

struct CanFrame {
  uint16_t id;
  uint8_t dlc;
  uint8_t data[8];
};

void encodeRpm(CanFrame *frame, int rpm) {
  uint16_t rpmEncoded = rpm * 4;
  frame->id = 0x7E8;
  frame->dlc = 8;
  frame->data[0] = 0x04;
  frame->data[1] = 0x41;
  frame->data[2] = 0x0C;
  frame->data[3] = rpmEncoded >> 8;
  frame->data[4] = rpmEncoded & 0xFF;
  for (int i = 5; i < 8; i++) {
    frame->data[i] = 0;
  }
}

unsigned long lastReadTime = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}

void loop() {
  if (millis() - lastReadTime >= WAIT_TIME) {
    int rawRpm = analogRead(RPM_PIN);
    int rpm = (long)rawRpm * 8000 / 4095;
    CanFrame rpmFrame;
    encodeRpm(&rpmFrame, rpm);

    Serial.print(rpmFrame.id, HEX);
    Serial.print(" [");
    Serial.print(rpmFrame.dlc);
    Serial.print("] ");
    for (int i = 0; i < 8; i++) {
      if (rpmFrame.data[i] < 0x10) {
        Serial.print("0");
      }
      Serial.print(rpmFrame.data[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    int rawTemp = analogRead(TEMP_PIN);
    int celcius = (long)rawTemp * 180 / 4095 - 40;
    int rawSpeed = analogRead(SPEED_PIN);
    int speed = (long)rawSpeed * 250 / 4095;
    Serial.print("RPM: ");
    Serial.print(rpm);
    Serial.print("  TEMP: ");
    Serial.print(celcius);
    Serial.print("  SPEED: ");
    Serial.println(speed);

    lastReadTime = millis();
  }
}
