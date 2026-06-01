const int BUTTON_PIN = 2;  // Pino do botão
const int LED_PIN = 13;     // Pino do LED

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Usando pull-up interno
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Serial.println("Aguardando botão pressionado...");
  
  while (digitalRead(BUTTON_PIN) == HIGH) {
    // Aguarda botão ser pressionado (HIGH porque está em pull-up)
    delay(10);  // Pequeno delay para debounce
  }
  
  // Botão foi pressionado
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
  Serial.println("Botão pressionado!");
  delay(2000);  // Aguarda 2 segundos antes de repetir
}