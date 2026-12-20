
const int voltagePin = 34;
const int currentPin = 35;

float voltage = 0;
float current = 0;
float power = 0;
float energyWh = 0;

unsigned long previousTime = 0;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  previousTime = millis();

  Serial.println("ESP32 Smart Energy Monitor");
  Serial.println("--------------------------");
}

void loop() {
  unsigned long currentTime = millis();

  // Read potentiometer ADC values
  int voltageADC = analogRead(voltagePin);
  int currentADC = analogRead(currentPin);

  // Convert ADC values into simulated readings
  voltage = (voltageADC / 4095.0) * 12.0;
  current = (currentADC / 4095.0) * 2.0;

  // Calculate power
  power = voltage * current;

  // Calculate elapsed time in hours
  float elapsedHours =
      (currentTime - previousTime) / 3600000.0;

  // Calculate energy in Wh
  energyWh += power * elapsedHours;

  previousTime = currentTime;

  float energyKWh = energyWh / 1000.0;

  Serial.println("--------------------------");
  Serial.print("Voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(current, 2);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(power, 2);
  Serial.println(" W");

  Serial.print("Energy: ");
  Serial.print(energyWh, 5);
  Serial.println(" Wh");

  Serial.print("Energy: ");
  Serial.print(energyKWh, 7);
  Serial.println(" kWh");

  delay(1000);
}
