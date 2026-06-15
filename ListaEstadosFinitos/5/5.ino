int start = 2;
int stop = 3;

int s1 = 4; // sensor do cilindro
int s2 = 5; // sensor da chapa
int s3 = 6; // sensor da caixa

int m1 = 8;       // esteira das chapas
int m2 = 9;       // esteira das caixas
int c1 = 10;      // cilindro de corte
int lampada = 11; // lâmpada ligada

int etapa = 0;
int cortes = 0;

bool chapaOk = false;
bool caixaOk = false;

void setup() {
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);

  pinMode(s1, INPUT_PULLUP);
  pinMode(s2, INPUT_PULLUP);
  pinMode(s3, INPUT_PULLUP);

  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(c1, OUTPUT);
  pinMode(lampada, OUTPUT);

  pararTudo();
}

void loop() {

  if (digitalRead(stop) == LOW) {
    pararTudo();
    etapa = 0;
    cortes = 0;
    chapaOk = false;
    caixaOk = false;
  }

  switch (etapa) {

    case 0:
      // Espera o START

      if (digitalRead(start) == LOW) {
        digitalWrite(lampada, HIGH);
        cortes = 0;
        chapaOk = false;
        caixaOk = false;
        etapa = 1;
      }

      break;


    case 1:
      // Leva a chapa até S2 e a caixa até S3

      if (chapaOk == false) {
        digitalWrite(m1, HIGH);
      }

      if (caixaOk == false) {
        digitalWrite(m2, HIGH);
      }

      if (digitalRead(s2) == LOW) {
        digitalWrite(m1, LOW);
        chapaOk = true;
      }

      if (digitalRead(s3) == LOW) {
        digitalWrite(m2, LOW);
        caixaOk = true;
      }

      if (chapaOk == true && caixaOk == true) {
        etapa = 2;
      }

      break;


    case 2:
      // Corta a chapa

      digitalWrite(c1, HIGH);

      if (digitalRead(s1) == LOW) {
        digitalWrite(c1, LOW);

        cortes++;

        chapaOk = false;

        if (cortes >= 5) {
          etapa = 3;
        } else {
          etapa = 1;
        }
      }

      break;


    case 3:
      // Depois de 5 chapas, leva a próxima caixa até S3

      digitalWrite(m2, HIGH);

      if (digitalRead(s3) == LOW) {
        digitalWrite(m2, LOW);
        digitalWrite(lampada, LOW);

        etapa = 0;
      }

      break;
  }
}

void pararTudo() {
  digitalWrite(m1, LOW);
  digitalWrite(m2, LOW);
  digitalWrite(c1, LOW);
  digitalWrite(lampada, LOW);
}