const int NUM_SENSORS = 4;
int sensorPins[] = {A0, A1, A2, A3};  // Sensores nos pinos analógicos
int sensorValues[NUM_SENSORS];

void setup() {
  Serial.begin(9600);
}

void loop() {
  // Lê todos os sensores
  for (int i = 0; i < NUM_SENSORS; i++) {
    sensorValues[i] = analogRead(sensorPins[i]);
  }
  
  // Exibe valores
  Serial.println("=== LEITURA DOS SENSORES ===");
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(" (pino A");
    Serial.print(i);
    Serial.print("): ");
    Serial.println(sensorValues[i]);
  }
  
  Serial.println("---------------------------");
  delay(1000);  // Aguarda 1 segundo para próxima leitura
}