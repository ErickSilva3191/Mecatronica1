int start = 2;
int stop = 3;

int s1 = 4;
int s2 = 5;
int s3 = 6;
int s4 = 7;

int m1 = 8;
int lampada = 9;
int c1 = 10;
int c2 = 11;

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
        digitalWrite(m1, HIGH);  // liga esteira
        digitalWrite(c1, HIGH);  // C1 avança
        etapa = 1;
      }

      break;


    case 1:
      // Caixa chega no sensor S1

      if (digitalRead(s1) == LOW) {
        digitalWrite(c1, LOW);   // C1 recua
        etapa = 2;
      }

      break;


    case 2:
      // Esteira continua até a caixa chegar em S2

      if (digitalRead(s2) == LOW) {
        digitalWrite(m1, LOW);   // para esteira
        digitalWrite(c2, LOW);   // C2 recua
        etapa = 3;
      }

      break;


    case 3:
      // C2 recua até tocar S3

      if (digitalRead(s3) == LOW) {
        tempo = millis();        // começa a contar 6 segundos
        etapa = 4;
      }

      break;


    case 4:
      // Enche a caixa por 6 segundos

      if (millis() - tempo >= 6000) {
        digitalWrite(c2, HIGH);  // C2 avança novamente
        digitalWrite(m1, HIGH);  // liga esteira
        etapa = 5;
      }

      break;


    case 5:
      // Caixa chega no sensor S4

      if (digitalRead(s4) == LOW) {
        digitalWrite(m1, LOW);       // para esteira
        digitalWrite(lampada, LOW);  // apaga lâmpada
        etapa = 0;                   // pronto para novo ciclo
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