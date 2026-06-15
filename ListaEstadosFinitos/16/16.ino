int L = 2;   // liga
int D = 3;   // desliga

int A = 4;   // sensor baixo
int B = 5;   // sensor médio
int C = 6;   // sensor alto

int selP = 7; // seletor pequena
int selM = 8; // seletor média
int selG = 9; // seletor grande

int motor = 10;
int alarme = 11;

bool ligado = false;

void setup() {
  pinMode(L, INPUT_PULLUP);
  pinMode(D, INPUT_PULLUP);

  pinMode(A, INPUT_PULLUP);
  pinMode(B, INPUT_PULLUP);
  pinMode(C, INPUT_PULLUP);

  pinMode(selP, INPUT_PULLUP);
  pinMode(selM, INPUT_PULLUP);
  pinMode(selG, INPUT_PULLUP);

  pinMode(motor, OUTPUT);
  pinMode(alarme, OUTPUT);
}

void loop() {

  // Botão liga
  if (digitalRead(L) == LOW) {
    ligado = true;
    digitalWrite(alarme, LOW);
  }

  // Botão desliga
  if (digitalRead(D) == LOW) {
    ligado = false;
    digitalWrite(alarme, LOW);
  }

  if (ligado == true) {
    digitalWrite(motor, HIGH);

    // Selecionado PEQUENA, mas passou média ou grande
    if (digitalRead(selP) == LOW && digitalRead(B) == LOW) {
      erro();
    }

    // Selecionado MÉDIA, mas passou pequena ou grande
    if (digitalRead(selM) == LOW) {
      if (digitalRead(A) == LOW && digitalRead(B) == HIGH) {
        erro(); // pequena
      }

      if (digitalRead(C) == LOW) {
        erro(); // grande
      }
    }

    // Selecionado GRANDE, mas passou pequena ou média
    if (digitalRead(selG) == LOW && digitalRead(A) == LOW && digitalRead(C) == HIGH) {
      erro();
    }
  } 
  
  else {
    digitalWrite(motor, LOW);
  }
}

void erro() {
  ligado = false;
  digitalWrite(motor, LOW);
  digitalWrite(alarme, HIGH);
}