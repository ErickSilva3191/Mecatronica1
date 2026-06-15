int start = 2;
int stop = 3;

int s1 = 4; // C1 avançado
int s2 = 5; // C2 avançado
int s3 = 6; // C3 avançado
int s4 = 7; // material detectado

int m1 = 8;       // esteira
int c1 = 9;       // fixador
int c2 = 10;      // corte
int c3 = 11;      // dobra
int lampada = 12; // lâmpada ligada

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
  pinMode(c1, OUTPUT);
  pinMode(c2, OUTPUT);
  pinMode(c3, OUTPUT);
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
      // Espera START

      if (digitalRead(start) == LOW) {
        digitalWrite(lampada, HIGH);
        digitalWrite(m1, HIGH); // liga esteira
        etapa = 1;
      }

      break;


    case 1:
      // Esteira leva o material até S4

      if (digitalRead(s4) == LOW) {
        digitalWrite(m1, LOW);  // para esteira
        digitalWrite(c1, HIGH); // C1 avança
        etapa = 2;
      }

      break;


    case 2:
      // C1 avança até S1

      if (digitalRead(s1) == LOW) {
        tempo = millis();
        etapa = 3;
      }

      break;


    case 3:
      // Espera 2 segundos antes de dobrar

      if (millis() - tempo >= 2000) {
        digitalWrite(c3, HIGH); // C3 avança para dobrar
        etapa = 4;
      }

      break;


    case 4:
      // C3 avança até S3

      if (digitalRead(s3) == LOW) {
        tempo = millis();
        etapa = 5;
      }

      break;


    case 5:
      // Espera 2 segundos antes de cortar

      if (millis() - tempo >= 2000) {
        digitalWrite(c2, HIGH); // C2 avança para cortar
        etapa = 6;
      }

      break;


    case 6:
      // C2 avança até S2

      if (digitalRead(s2) == LOW) {
        // todos os cilindros recuam juntos
        digitalWrite(c1, LOW);
        digitalWrite(c2, LOW);
        digitalWrite(c3, LOW);

        digitalWrite(lampada, LOW);

        etapa = 0; // pronto para novo ciclo
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(c1, LOW);
  digitalWrite(c2, LOW);
  digitalWrite(c3, LOW);
  digitalWrite(lampada, LOW);
}