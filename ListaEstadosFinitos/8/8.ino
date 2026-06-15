int start = 2;
int stop = 3;

int s1 = 4; // peça no início
int s2 = 5; // sensor indutivo - metal
int s3 = 6; // sensor capacitivo - plástico
int s4 = 7; // cilindro C2 avançado
int s5 = 8; // cilindro C1 avançado

int m1 = 9;       // esteira
int c1 = 10;      // cilindro do plástico
int c2 = 11;      // cilindro do metal
int lampada = 12; // lâmpada ligada

int etapa = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);
  pinMode(s4, INPUT_PULLUP);
  pinMode(s5, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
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
      // Espera uma peça chegar no sensor S1

      if (digitalRead(s1) == LOW) {
        digitalWrite(m1, HIGH);
        etapa = 2;
      }

      break;


    case 2:
      // Esteira ligada, esperando identificar o material

      if (digitalRead(s2) == LOW) {
        // Sensor indutivo detectou metal
        digitalWrite(c2, HIGH);
        etapa = 3;
      }

      if (digitalRead(s3) == LOW) {
        // Sensor capacitivo detectou plástico
        digitalWrite(c1, HIGH);
        etapa = 4;
      }

      break;


    case 3:
      // Peça metálica vai para a rampa do metal

      if (digitalRead(s4) == LOW) {
        pararTudo();
        etapa = 0;
      }

      break;


    case 4:
      // Peça plástica vai para a rampa do plástico

      if (digitalRead(s5) == LOW) {
        pararTudo();
        etapa = 0;
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(c1, LOW);
  digitalWrite(c2, LOW);
  digitalWrite(lampada, LOW);
}