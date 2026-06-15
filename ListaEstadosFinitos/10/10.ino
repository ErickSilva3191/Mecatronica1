int start = 2;

int s1 = 3; // C1 avançado, peça presa
int s2 = 4; // C2 avançado, furadeira embaixo
int s3 = 5; // C2 recuado, furadeira em cima
int s4 = 6; // C1 recuado

int c1 = 8;       // cilindro que prende a peça
int c2 = 9;       // cilindro da furadeira
int motor = 10;   // motor da furadeira
int lampada = 11; // lâmpada ligada

int etapa = 0;

void setup() {
  pinMode(start, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);
  pinMode(s4, INPUT_PULLUP);

  pinMode(c1, OUTPUT);
  pinMode(c2, OUTPUT);
  pinMode(motor, OUTPUT);
  pinMode(lampada, OUTPUT);

  pararTudo();
}

void loop() {

  switch (etapa) {

    case 0:
      // Espera apertar START

      if (digitalRead(start) == LOW) {
        digitalWrite(lampada, HIGH);
        digitalWrite(c1, HIGH); // C1 avança e prende a peça
        etapa = 1;
      }

      break;


    case 1:
      // Espera C1 prender a peça

      if (digitalRead(s1) == LOW) {
        digitalWrite(motor, HIGH); // liga motor da furadeira
        digitalWrite(c2, HIGH);    // C2 avança
        etapa = 2;
      }

      break;


    case 2:
      // Espera a furadeira chegar embaixo

      if (digitalRead(s2) == LOW) {
        digitalWrite(c2, LOW); // C2 recua
        etapa = 3;
      }

      break;


    case 3:
      // Espera a furadeira voltar para cima

      if (digitalRead(s3) == LOW) {
        digitalWrite(motor, LOW); // desliga motor
        digitalWrite(c1, LOW);    // C1 recua
        etapa = 4;
      }

      break;


    case 4:
      // Espera C1 recuar e finaliza o ciclo

      if (digitalRead(s4) == LOW) {
        pararTudo();
        etapa = 0;
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(c1, LOW);
  digitalWrite(c2, LOW);
  digitalWrite(motor, LOW);
  digitalWrite(lampada, LOW);
}