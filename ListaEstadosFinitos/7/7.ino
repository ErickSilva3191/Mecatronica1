int start = 2;
int stop = 3;

int s1 = 4;   // cilindro C1 avançado
int s2 = 5;   // sensor peça grande
int s3 = 6;   // sensor peça pequena
int s4 = 7;   // posição para empurrar peça pequena
int s5 = A0;  // caixa pequenas
int s6 = A1;  // caixa grandes

int m1 = 8;
int lampada = 9;
int c1 = 10;
int c2 = 11;

int etapa = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);
  pinMode(s4, INPUT_PULLUP);
  pinMode(s5, INPUT_PULLUP);
  pinMode(s6, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(lampada, OUTPUT);
  pinMode(c1, OUTPUT);
  pinMode(c2, OUTPUT);

  pararTudo();
}

void loop() {

  if (digitalRead(stop) == LOW) {
    pararTudo();
    etapa = 0;
  }

  switch (etapa) {

    case 0:
      // Espera START

      if (digitalRead(start) == LOW) {
        digitalWrite(lampada, HIGH);
        digitalWrite(m1, HIGH);
        digitalWrite(c1, HIGH);

        etapa = 1;
      }

      break;


    case 1:
      // Espera o cilindro C1 avançar

      if (digitalRead(s1) == LOW) {
        etapa = 2;
      }

      break;


    case 2:
      // Verifica se a peça é grande ou pequena

      if (digitalRead(s2) == LOW) {
        // peça grande
        etapa = 3;
      }

      if (digitalRead(s3) == LOW) {
        // peça pequena
        etapa = 4;
      }

      break;


    case 3:
      // Peça grande segue até a caixa dos grandes

      if (digitalRead(s6) == LOW) {
        pararTudo();
        etapa = 0;
      }

      break;


    case 4:
      // Peça pequena chega em S4 e C2 empurra

      if (digitalRead(s4) == LOW) {
        digitalWrite(c2, HIGH);
        etapa = 5;
      }

      break;


    case 5:
      // Peça pequena chega na caixa das pequenas

      if (digitalRead(s5) == LOW) {
        pararTudo();
        etapa = 0;
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(lampada, LOW);
  digitalWrite(c1, LOW);
  digitalWrite(c2, LOW);
}