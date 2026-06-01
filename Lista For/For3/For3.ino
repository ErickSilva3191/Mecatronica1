int ledPins[] = {3, 4, 5, 6, 7};  // Pinos dos LEDs
const int NUM_LEDS = 5;

void setup() {
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  // Acende um LED por vez
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(500);  // LED aceso por 500ms
    digitalWrite(ledPins[i], LOW);
  }
  
  delay(1000);  // Pausa entre repetições
}