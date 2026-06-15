int start = 2;
int stop = 3;

int s1 = 4; // peça no início
int s2 = 5; // fim da esteira M1
int s3 = 6; // fim da esteira M2

int m1 = 8;
int m2 = 9;
int lampada = 10;
int limite = 11;

int etapa = 0;
int contador = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(lampada, OUTPUT);
  pinMode(limite, OUTPUT);

  pararTudo();
}

void loop() {

  if (digitalRead(stop) == LOW) {
    pararTudo();
    contador = 0;
    etapa = 0;
  }

  switch (etapa) {

    case 0:
      // Espera START

      if (digitalRead(start) == LOW && contador < 5) {
        digitalWrite(lampada, HIGH);
        etapa = 1;
      }

      break;


    case 1:
      // Espera existir peça em S1

      if (digitalRead(s1) == LOW) {
        digitalWrite(m1, HIGH);
        etapa = 2;
      }

      break;


    case 2:
      // M1 leva a peça até S2

      if (digitalRead(s2) == LOW) {
        digitalWrite(m1, LOW);
        digitalWrite(m2, HIGH);
        etapa = 3;
      }

      break;


    case 3:
      // M2 leva a peça até S3

      if (digitalRead(s3) == LOW) {
        digitalWrite(m2, LOW);
        digitalWrite(lampada, LOW);

        contador++;

        if (contador >= 5) {
          digitalWrite(limite, HIGH);
          etapa = 4;
        } else {
          etapa = 0;
        }
      }

      break;


    case 4:
      // Limite de 5 peças atingido
      // Aguarda apertar STOP para zerar

      digitalWrite(limite, HIGH);
      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(m2, LOW);
  digitalWrite(lampada, LOW);
  digitalWrite(limite, LOW);
}