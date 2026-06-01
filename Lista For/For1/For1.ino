const int LED_PIN = 13;  // Pino do LED

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; i < 20; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(500);  // 0.5 segundo ligado
    digitalWrite(LED_PIN, LOW);
    delay(500);  // 0.5 segundo desligado
  }
  
  delay(3000);  // Espera 3 segundos antes de começar novamente
}