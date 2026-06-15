// Pinos
int modo = 2;        // chave Manual/Automático
int botaoLiga = 3;   
int botaoDesl = 4;   
int nivelBaixo = 5;  
int nivelAlto = 6;   
int bomba = 8;       

bool estadoBomba = false;

void setup() {
  pinMode(modo, INPUT_PULLUP);
  pinMode(botaoLiga, INPUT_PULLUP);
  pinMode(botaoDesl, INPUT_PULLUP);
  pinMode(nivelBaixo, INPUT_PULLUP);
  pinMode(nivelAlto, INPUT_PULLUP);

  pinMode(bomba, OUTPUT);
  digitalWrite(bomba, LOW);
}

void loop() {
  int modoSelecionado;

  // Com INPUT_PULLUP:
  // LOW = acionado
  // HIGH = desligado

  if (digitalRead(modo) == LOW) {
    modoSelecionado = 1; // Automático
  } else {
    modoSelecionado = 0; // Manual
  }

  switch (modoSelecionado) {

    case 0:
      // MODO MANUAL

      if (digitalRead(botaoLiga) == LOW) {
        estadoBomba = true;
      }

      if (digitalRead(botaoDesl) == LOW) {
        estadoBomba = false;
      }

      break;


    case 1:
      // MODO AUTOMÁTICO

      if (digitalRead(nivelBaixo) == LOW) {
        delay(10000);          // espera 10 segundos
        estadoBomba = true;    // liga a bomba
      }

      if (digitalRead(nivelAlto) == LOW) {
        delay(10000);          // espera 10 segundos
        estadoBomba = false;   // desliga a bomba
      }

      break;
  }

  // Atualiza a saída da bomba
  if (estadoBomba == true) {
    digitalWrite(bomba, HIGH);
  } else {
    digitalWrite(bomba, LOW);
  }
}