float voltage = 12.0;
float current = 0.5;

float power;
float energy = 0;

unsigned long previousTime;

void setup() {
  Serial.begin(115200);
  previousTime = millis();

  Serial.println("SMART ENERGY MONITOR");
}

void loop() {

  power = voltage * current;

  unsigned long currentTime = millis();

  float elapsedTime =
    (currentTime - previousTime) / 3600000.0;

  energy += power * elapsedTime;

  previousTime = currentTime;

  Serial.println("--------------------");

  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(current * 1000);
  Serial.println(" mA");

  Serial.print("Power: ");
  Serial.print(power);
  Serial.println(" W");

  Serial.print("Energy: ");
  Serial.print(energy, 6);
  Serial.println(" Wh");

  delay(1000);
}
