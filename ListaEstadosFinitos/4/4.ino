int start = 2;
int stop = 3;

int s1 = 4; // caixa das altas
int s2 = 5; // caixa das baixas
int s3 = 6; // sensor peça baixa
int s4 = 7; // sensor peça alta

int altas = 8;
int baixas = 9;
int lampada = 10;

int etapa = 0;
unsigned long tempo = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);
  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);
  pinMode(s4, INPUT_PULLUP);

  pinMode(altas, OUTPUT);
  pinMode(baixas, OUTPUT);
  pinMode(lampada, OUTPUT);
}

void loop() {

  if (digitalRead(stop) == LOW) {
    parar();
    etapa = 0;
  }

  switch (etapa) {

    case 0:
      if (digitalRead(start) == LOW) {
        digitalWrite(lampada, HIGH);
        tempo = millis();
        etapa = 1;
      }
      break;

    case 1:
      if (millis() - tempo >= 2000) {

        if (digitalRead(s4) == LOW) {
          digitalWrite(altas, HIGH);
          etapa = 2;
        }

        if (digitalRead(s3) == LOW) {
          digitalWrite(baixas, HIGH);
          etapa = 2;
        }
      }
      break;

    case 2:
      if (digitalRead(altas) == HIGH && digitalRead(s1) == LOW) {
        parar();
        etapa = 0;
      }

      if (digitalRead(baixas) == HIGH && digitalRead(s2) == LOW) {
        parar();
        etapa = 0;
      }
      break;
  }
}

void parar() {
  digitalWrite(altas, LOW);
  digitalWrite(baixas, LOW);
  digitalWrite(lampada, LOW);
}