#define RPM_PIN 34
#define TEMP_PIN 35
#define SPEED_PIN 32
void setup() {
  
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}

void loop() {
  int rawRpm = analogRead(RPM_PIN);
  int rpm = (long)rawRpm * 8000 / 4095;
  int rawTemp = analogRead(TEMP_PIN);
  int rawSpeed = analogRead(SPEED_PIN);
  Serial.print("RPM: ");
  Serial.print(rpm);
  Serial.print("  TEMP: ");
  Serial.print(rawTemp);
  Serial.print("  SPEED: ");
  Serial.println(rawSpeed);
  


  delay(200); 
}
