int start = 2;
int stop = 3;

int s1 = 4;
int s2 = 5;
int s3 = 6;

int m1 = 8;       // esteira
int lampada = 9;  // lâmpada ligada
int c1 = 10;      // cilindro
int v1 = 11;      // ventoinha

int etapa = 0;
unsigned long tempo = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(lampada, OUTPUT);
  pinMode(c1, OUTPUT);
  pinMode(v1, OUTPUT);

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
        digitalWrite(m1, HIGH); // liga esteira
        digitalWrite(c1, HIGH); // C1 avança
        etapa = 1;
      }

      break;


    case 1:
      // C1 fica avançado até a peça passar por S1

      if (digitalRead(s1) == LOW) {
        digitalWrite(c1, LOW); // C1 recua
        etapa = 2;
      }

      break;


    case 2:
      // Esteira continua até a peça chegar em S2

      if (digitalRead(s2) == LOW) {
        digitalWrite(m1, LOW); // para esteira
        digitalWrite(v1, HIGH); // liga resfriamento
        tempo = millis();
        etapa = 3;
      }

      break;


    case 3:
      // Resfriamento por 5 segundos

      if (millis() - tempo >= 5000) {
        digitalWrite(v1, LOW); // desliga ventoinha
        digitalWrite(m1, HIGH); // liga esteira
        etapa = 4;
      }

      break;


    case 4:
      // Peça passa por S3 e finaliza o ciclo

      if (digitalRead(s3) == LOW) {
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
  digitalWrite(v1, LOW);
}