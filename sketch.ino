#define RPM_PIN 34
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}

void loop() {
  int x = analogRead(RPM_PIN);
  Serial.println((x));


  // put your main code here, to run repeatedly:
  delay(200); // this speeds up the simulation
}
