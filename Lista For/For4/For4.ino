// Array com as cores em sequência
const int leds[] = {8, 9, 10};  // Verde, Amarelo, Vermelho
const char* cores[] = {"VERDE", "AMARELO", "VERMELHO"};
const int tempos[] = {5000, 2000, 4000};  // Tempos em ms

const int NUM_CORES = 3;

void setup() {
  for (int i = 0; i < NUM_CORES; i++) {
    pinMode(leds[i], OUTPUT);
  }
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < NUM_CORES; i++) {
    // Apaga todos os LEDs
    for (int j = 0; j < NUM_CORES; j++) {
      digitalWrite(leds[j], LOW);
    }
    
    // Acende o LED atual
    digitalWrite(leds[i], HIGH);
    
    Serial.print("Sinal: ");
    Serial.print(cores[i]);
    Serial.print(" por ");
    Serial.print(tempos[i] / 1000);
    Serial.println(" segundos");
    
    delay(tempos[i]);
  }
}