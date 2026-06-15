// Entradas
int start1 = 2;
int stop1 = 3;
int start2 = 4;
int stop2 = 5;
int nivelAlto = 6;
int nivelBaixo = 7;

// Saídas
int bomba1 = 8;
int bomba2 = 9;
int misturador = 10;
int vapor = 11;
int valvulaDreno = 12;
int bombaDreno = 13;

int etapa = 0;
int contador = 0;

bool estadoBomba1 = false;
bool estadoBomba2 = false;

unsigned long tempoMistura = 0;

void setup() {
  pinMode(start1, INPUT_PULLUP);
  pinMode(stop1, INPUT_PULLUP);
  pinMode(start2, INPUT_PULLUP);
  pinMode(stop2, INPUT_PULLUP);
  pinMode(nivelAlto, INPUT_PULLUP);
  pinMode(nivelBaixo, INPUT_PULLUP);

  pinMode(bomba1, OUTPUT);
  pinMode(bomba2, OUTPUT);
  pinMode(misturador, OUTPUT);
  pinMode(vapor, OUTPUT);
  pinMode(valvulaDreno, OUTPUT);
  pinMode(bombaDreno, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  switch (etapa) {

    case 0:
      // ENCHIMENTO DO TANQUE

      if (digitalRead(start1) == LOW) {
        estadoBomba1 = true;
      }

      if (digitalRead(stop1) == LOW) {
        estadoBomba1 = false;
      }

      if (digitalRead(start2) == LOW) {
        estadoBomba2 = true;
      }

      if (digitalRead(stop2) == LOW) {
        estadoBomba2 = false;
      }

      digitalWrite(bomba1, estadoBomba1);
      digitalWrite(bomba2, estadoBomba2);

      if (digitalRead(nivelAlto) == LOW) {
        estadoBomba1 = false;
        estadoBomba2 = false;

        digitalWrite(bomba1, LOW);
        digitalWrite(bomba2, LOW);

        tempoMistura = millis();
        etapa = 1;
      }

      break;


    case 1:
      // MISTURA E AQUECIMENTO POR 10 SEGUNDOS

      digitalWrite(misturador, HIGH);
      digitalWrite(vapor, HIGH);

      if (millis() - tempoMistura >= 10000) {
        digitalWrite(misturador, LOW);
        digitalWrite(vapor, LOW);

        etapa = 2;
      }

      break;


    case 2:
      // DRENAGEM DO TANQUE

      digitalWrite(valvulaDreno, HIGH);
      digitalWrite(bombaDreno, HIGH);

      if (digitalRead(nivelBaixo) == LOW) {
        digitalWrite(valvulaDreno, LOW);
        digitalWrite(bombaDreno, LOW);

        contador++;

        Serial.print("Processos completos: ");
        Serial.println(contador);

        etapa = 0;
      }

      break;
  }
}