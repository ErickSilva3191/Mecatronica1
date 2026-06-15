// Entradas
int start = 2;
int stop = 3;
int sp1 = 4;   // garrafa na posição P1
int st1 = 5;   // tampinha disponível
int st2 = 6;   // verifica tampa em P2
int sr = 7;    // coroamento recuado
int sa = 8;    // coroamento avançado

// Saídas
int m1 = 9;    // esteira das garrafas
int cr = 10;   // motor do coroamento
int ft = 11;   // alarme falta de tampinha
int fc = 12;   // alarme falha de coroamento

int etapa = 0;
int contador = 0;

bool chegouAvancado = false;
bool alarmeFT = false;
bool alarmeFC = false;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);
  pinMode(sp1, INPUT_PULLUP);
  pinMode(st1, INPUT_PULLUP);
  pinMode(st2, INPUT_PULLUP);
  pinMode(sr, INPUT_PULLUP);
  pinMode(sa, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(cr, OUTPUT);
  pinMode(ft, OUTPUT);
  pinMode(fc, OUTPUT);

  Serial.begin(9600);

  desligarTudo();
}

void loop() {

  // Botão STOP para tudo
  if (digitalRead(stop) == LOW) {
    etapa = 0;
    desligarTudo();
  }

  digitalWrite(ft, alarmeFT);
  digitalWrite(fc, alarmeFC);

  switch (etapa) {

    case 0:
      // SISTEMA PARADO

      digitalWrite(m1, LOW);
      digitalWrite(cr, LOW);

      if (digitalRead(start) == LOW) {

        // Se já tampou 24 garrafas, começa nova contagem
        if (contador >= 24) {
          contador = 0;
        }

        alarmeFT = false;
        alarmeFC = false;
        chegouAvancado = false;

        etapa = 1;
      }

      break;


    case 1:
      // LIGA ESTEIRA M1 ATÉ A GARRAFA CHEGAR EM P1

      digitalWrite(m1, HIGH);

      if (digitalRead(sp1) == LOW) {
        digitalWrite(m1, LOW);

        // Verifica se tem tampinha disponível
        if (digitalRead(st1) == HIGH) {
          alarmeFT = true;
          etapa = 0;
        } else {
          chegouAvancado = false;
          etapa = 2;
        }
      }

      break;


    case 2:
      // ACIONA O COROAMENTO

      digitalWrite(cr, HIGH);

      // Detectou posição avançada
      if (digitalRead(sa) == LOW) {
        chegouAvancado = true;
      }

      // Depois de avançar, espera voltar para o sensor SR
      if (chegouAvancado == true && digitalRead(sr) == LOW) {
        digitalWrite(cr, LOW);

        // Verifica se a garrafa em P2 está com tampa
        if (contador > 0 && digitalRead(st2) == HIGH) {
          alarmeFC = true;
          etapa = 0;
        } else {
          contador++;

          Serial.print("Garrafas tampadas: ");
          Serial.println(contador);

          if (contador >= 24) {
            etapa = 0;
          } else {
            etapa = 1;
          }
        }
      }

      break;
  }
}

void desligarTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(cr, LOW);
}