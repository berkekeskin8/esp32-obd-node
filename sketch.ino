#define RPM_PIN    34
#define TEMP_PIN   35
#define SPEED_PIN  32
#define WAIT_TIME  200

struct CanFrame {
  uint16_t id;
  uint8_t  dlc;
  uint8_t  data[8];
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

void encodeTemp(CanFrame *frame, int celsius) {
  uint8_t tempEncoded = celsius + 40;     
  frame->id = 0x7E8;
  frame->dlc = 8;
  frame->data[0] = 0x03;
  frame->data[1] = 0x41;
  frame->data[2] = 0x05;                  
  frame->data[3] = tempEncoded;
  for (int i = 4; i < 8; i++) {
    frame->data[i] = 0;
  }
}

void encodeSpeed(CanFrame *frame, int speed) {
  uint8_t speedEncoded = speed;           
  frame->id = 0x7E8;
  frame->dlc = 8;
  frame->data[0] = 0x03;
  frame->data[1] = 0x41;
  frame->data[2] = 0x0D;                  
  frame->data[3] = speedEncoded;
  for (int i = 4; i < 8; i++) {
    frame->data[i] = 0;
  }
}

int decodeRpm(const CanFrame *frame) {
  uint16_t raw = (frame->data[3] << 8) | frame->data[4];
  int rpm = raw / 4;
  return rpm;
}

int decodeTemp(const CanFrame *frame) {
  uint8_t raw = frame->data[3];
  int temp = raw - 40;
  return temp;
}

int decodeSpeed(const CanFrame *frame) {
  uint8_t raw = frame->data[3];
  int speed = raw;
  return speed;
}



void printFrame(const CanFrame *frame) {
  Serial.print(frame->id, HEX);
  Serial.print(" [");
  Serial.print(frame->dlc);
  Serial.print("] ");
  for (int i = 0; i < 8; i++) {
    if (frame->data[i] < 0x10) {
      Serial.print("0");
    }
    Serial.print(frame->data[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}



unsigned long lastReadTime = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}

void loop() {
  if (millis() - lastReadTime >= WAIT_TIME) {
    
    int rpm     = (long)analogRead(RPM_PIN)   * 8000 / 4095;
    int celsius = (long)analogRead(TEMP_PIN)  * 180  / 4095 - 40;
    int speed   = (long)analogRead(SPEED_PIN) * 250  / 4095;

    
    CanFrame rpmFrame, tempFrame, speedFrame;
    encodeRpm(&rpmFrame, rpm);
    encodeTemp(&tempFrame, celsius);
    encodeSpeed(&speedFrame, speed);

      
    int rpmBack   = decodeRpm(&rpmFrame);
    int tempBack  = decodeTemp(&tempFrame);
    int speedBack = decodeSpeed(&speedFrame);

    if (rpmBack == rpm) {
      Serial.println("RPM OK");
    } else {
      Serial.println("RPM FAIL");
    }

    if (tempBack == celsius) {
      Serial.println("TEMP OK");
    } else {
      Serial.println("TEMP FAIL");
    }

    if (speedBack == speed) {
      Serial.println("SPEED OK");
    } else {
      Serial.println("SPEED FAIL");
    }

    
    Serial.print("RPM: ");
    Serial.print(rpm);
    Serial.print("  TEMP: ");
    Serial.print(celsius);
    Serial.print("  SPEED: ");
    Serial.println(speed);
    printFrame(&rpmFrame);
    printFrame(&tempFrame);
    printFrame(&speedFrame);
    Serial.println();

    lastReadTime = millis();
  }
}
