#define RPM_PIN 34
#define TEMP_PIN 35
#define SPEED_PIN 32
#define WAIT_TIME 200 

unsigned long lastReadTime = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}


void loop() {
  if (millis() - last_read_time >= WAIT_TIME){
    int rawRpm = analogRead(RPM_PIN);
    int rpm = (long)rawRpm * 8000 / 4095;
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
