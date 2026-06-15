int start = 2;
int stop = 3;

int s1 = 4; // cilindro C1 avançado
int s2 = 5; // peça no final da esteira M1
int s3 = 6; // cilindro C2 avançado
int s4 = 7; // peça chegou no final da esteira M2

int m1 = 8;
int m2 = 9;
int c1 = 10;
int c2 = 11;
int lampada = 12;

int etapa = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);
  pinMode(s4, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(c1, OUTPUT);
  pinMode(c2, OUTPUT);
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
      // Liga a esteira M1 até a peça chegar no sensor S2

      digitalWrite(m1, HIGH);

      if (digitalRead(s2) == LOW) {
        digitalWrite(m1, LOW);
        etapa = 2;
      }

      break;


    case 2:
      // Avança o cilindro C1 até o sensor S1

      digitalWrite(c1, HIGH);

      if (digitalRead(s1) == LOW) {
        etapa = 3;
      }

      break;


    case 3:
      // Avança o cilindro C2 até o sensor S3

      digitalWrite(c2, HIGH);

      if (digitalRead(s3) == LOW) {
        etapa = 4;
      }

      break;


    case 4:
      // Liga a esteira M2 até a peça chegar no sensor S4

      digitalWrite(m2, HIGH);

      if (digitalRead(s4) == LOW) {
        digitalWrite(m2, LOW);

        digitalWrite(c1, LOW); // cilindro C1 recua
        digitalWrite(c2, LOW); // cilindro C2 recua

        digitalWrite(lampada, LOW);

        etapa = 0; // pronto para novo ciclo
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(m2, LOW);
  digitalWrite(c1, LOW);
  digitalWrite(c2, LOW);
  digitalWrite(lampada, LOW);
}