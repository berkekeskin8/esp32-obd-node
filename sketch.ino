#define RPM_PIN 34
#define TEMP_PIN 35
#define SPEED_PIN 32
#define WAIT_TIME 200 
struct CanFrame{
  uint16_t id;
  uint8_t dlc;
  uint8_t data[8];
};

unsigned long lastReadTime = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}


void loop() {
  if (millis() - lastReadTime >= WAIT_TIME){
    int rawRpm = analogRead(RPM_PIN);
    int rpm = (long)rawRpm * 8000 / 4095;
    uint16_t rpmEncoded = rpm * 4;
    CanFrame rpmFrame;
    rpmFrame.id = 0x7E8;
    rpmFrame.dlc = 8;
    rpmFrame.data[0] = 0x04;
    rpmFrame.data[1] = 0x41;
    rpmFrame.data[2] = 0x0C;
    rpmFrame.data[3] = rpmEncoded >> 8;
    rpmFrame.data[4] = rpmEncoded & 0xFF;
    int i = 5;
    while (i<8){
      rpmFrame.data[i] = 0;
      i++;
    }
    Serial.print(rpmFrame.id, HEX);
    Serial.print(" [");
    Serial.print(rpmFrame.dlc);
    Serial.print("] ");
    for(int i = 0;i < 8;i++){
      if (rpmFrame.data[i] < 0x10) {
          Serial.print("0");
      }
      Serial.print(rpmFrame.data[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
    int rawTemp = analogRead(TEMP_PIN);
    int celcius = (long)rawTemp * 180/4095 - 40;
    int rawSpeed = analogRead(SPEED_PIN);
    int speed = (long)rawSpeed * 250/4095;
    Serial.print("RPM: ");
    Serial.print(rpm);
    Serial.print("  TEMP: ");
    Serial.print(celcius);
    Serial.print("  SPEED: ");
    Serial.println(speed);

    lastReadTime = millis();
  }
  
  
  


  // put your main code here, to run repeatedly:
  // this speeds up the simulation
}
