int start = 2;
int stop = 3;

int s1 = 4; // peça no início
int s2 = 5; // peça chegou no aquecimento
int s3 = 6; // peça chegou no resfriamento
int s4 = 7; // peça caiu na caixa

int m1 = 8;       // esteira
int r1 = 9;       // resistência de aquecimento
int v1 = 10;      // ventoinha de resfriamento
int lampada = 11; // lâmpada ligada

int etapa = 0;
unsigned long tempo = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);
  pinMode(s4, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(r1, OUTPUT);
  pinMode(v1, OUTPUT);
  pinMode(lampada, OUTPUT);

  pararTudo();
}

void loop() {

  if (digitalRead(stop) == LOW) {
    pararTudo();
    etapa = 0;
  }

  switch (etapa) {

    case 0:
      // Espera apertar START

      if (digitalRead(start) == LOW) {
        digitalWrite(lampada, HIGH);
        etapa = 1;
      }

      break;


    case 1:
      // Espera existir peça no sensor S1

      if (digitalRead(s1) == LOW) {
        digitalWrite(m1, HIGH);
        etapa = 2;
      }

      break;


    case 2:
      // Esteira leva a peça até S2

      if (digitalRead(s2) == LOW) {
        digitalWrite(m1, LOW);
        digitalWrite(r1, HIGH);
        tempo = millis();
        etapa = 3;
      }

      break;


    case 3:
      // Aquecimento por 3 segundos

      if (millis() - tempo >= 3000) {
        digitalWrite(r1, LOW);
        digitalWrite(m1, HIGH);
        etapa = 4;
      }

      break;


    case 4:
      // Esteira leva a peça até S3

      if (digitalRead(s3) == LOW) {
        digitalWrite(m1, LOW);
        digitalWrite(v1, HIGH);
        tempo = millis();
        etapa = 5;
      }

      break;


    case 5:
      // Resfriamento por 2 segundos

      if (millis() - tempo >= 2000) {
        digitalWrite(v1, LOW);
        digitalWrite(m1, HIGH);
        etapa = 6;
      }

      break;


    case 6:
      // Esteira leva a peça até cair na caixa, passando por S4

      if (digitalRead(s4) == LOW) {
        pararTudo();
        etapa = 0;
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(r1, LOW);
  digitalWrite(v1, LOW);
  digitalWrite(lampada, LOW);
}