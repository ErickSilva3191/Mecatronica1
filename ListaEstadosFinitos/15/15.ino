int A = 2;
int B = 3;
int R = 8;

int etapa = 0;
unsigned long tempo = 0;

void setup() {
  pinMode(A, INPUT_PULLUP);
  pinMode(B, INPUT_PULLUP);

  pinMode(R, OUTPUT);
  digitalWrite(R, LOW);
}

void loop() {
  bool botaoA = digitalRead(A) == LOW;
  bool botaoB = digitalRead(B) == LOW;

  switch (etapa) {

    case 0:
      // Espera os dois comandos iniciarem a manobra

      digitalWrite(R, LOW);

      if (botaoA || botaoB) {
        tempo = millis();
        etapa = 1;
      }

      break;


    case 1:
      // Um operador acionou, espera o outro por até 3 segundos

      if (botaoA && botaoB) {
        digitalWrite(R, HIGH);
        etapa = 2;
      }

      if (millis() - tempo > 3000) {
        digitalWrite(R, LOW);
        etapa = 3;
      }

      break;


    case 2:
      // Prensa ativada

      if (botaoA && botaoB) {
        digitalWrite(R, HIGH);
      } else {
        digitalWrite(R, LOW);
        tempo = millis();
        etapa = 4;
      }

      break;


    case 3:
      // Falhou: demorou mais de 3 segundos
      // Precisa soltar os dois botões para tentar de novo

      digitalWrite(R, LOW);

      if (!botaoA && !botaoB) {
        etapa = 0;
      }

      break;


    case 4:
      // Alguém tirou a mão
      // Tem até 3 segundos para voltar

      if (botaoA && botaoB) {
        digitalWrite(R, HIGH);
        etapa = 2;
      }

      if (millis() - tempo > 3000) {
        digitalWrite(R, LOW);
        etapa = 3;
      }

      break;
  }
}