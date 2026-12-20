
#define VOLTAGE_PIN 34
#define CURRENT_PIN 35

float voltage;
float current;
float power;
float energy = 0;

unsigned long previousTime;
unsigned long previousDisplay = 0;

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  previousTime = millis();

  Serial.println("SMART ENERGY MONITOR");
  Serial.println("ADC Simulation Started");
}

void loop() {

  int voltageADC = analogRead(VOLTAGE_PIN);
  int currentADC = analogRead(CURRENT_PIN);

  // Convert ADC readings into simulated values
  voltage = (voltageADC / 4095.0) * 12.0;
  current = (currentADC / 4095.0) * 2.0;

  // Calculate power
  power = voltage * current;

  // Calculate energy
  unsigned long currentTime = millis();

  float elapsedHours =
    (currentTime - previousTime) / 3600000.0;

  energy += power * elapsedHours;

  previousTime = currentTime;

  // Display readings every second
  if (currentTime - previousDisplay >= 1000) {

    Serial.println("--------------------");

    Serial.print("Voltage: ");
    Serial.print(voltage);
    Serial.println(" V");

    Serial.print("Current: ");
    Serial.print(current);
    Serial.println(" A");

    Serial.print("Power: ");
    Serial.print(power);
    Serial.println(" W");

    Serial.print("Energy: ");
    Serial.print(energy, 6);
    Serial.println(" Wh");

    previousDisplay = currentTime;
  }
}
