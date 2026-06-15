const int pin_botao_start = 2;
const int pin_botao_stop = 3;
const int pin_sensor1 = 4;
const int pin_sensor2 = 5;
const int pin_sensor3 = 6;
const int pin_sensor4 = 7;
const int motor_l = 8;
const int motor_r = 9;
const int led = 10;
unsigned int contagem_alta = 0;
unsigned int contagem_baixa = 0;
int estado = 0;
unsigned long tempo_ant = 0, tempo_atual = 0;

void setup() {
  pinMode(pin_botao_start, INPUT_PULLUP);
  pinMode(pin_botao_stop, INPT_PULLUP);
  pinMode(pin_sensor1, INPUT);
  pinMode(pin_sensor2, INPUT);
  pinMode(pin_sensor3, INPUT);
  pinMode(pin_sensor4, INPUT);
  pinMode(motor_l, OUTPUT);
  pinMode(motor_r, OUTPUT);
  pinMode(led, OUTPUT);
}

void loop() {
  bool stop = digitalRead(pin_botao_stop);
  if(!stop){
    estado = 0;
  }

  switch (estado){
    case 0:
    digitalWrite(led, 0);
    bool start = digitalRead(pin_botao_start);
    if(!start){
      estado = 1;
      digitalWrite(led, 1);
      tempo_ant = millis();
    }
    break;

    case 1:
    tempo_atual = millis();
    if((tempo_atual - tempo_ant) > 2000){
      estado = 2;
    }
    break;

    case 2:
    bool leitura_3 = digitalRead(pin_sensor3);
    bool leitura_4 = digitalRead(pin_sensor4);
    if(leitura_3 && leitura_4){
      estado = 3;
    }
    else if(leitura_3 && !leitura_4){
      estado = 4;
    }
    else{
      estado = 1;
    }
    break;

    case 3:
    digitalWrite(motor_l, 0);
    digitalWrite(motor_r, 1);
    bool leitura_1 = digitalRead(pin_sensor1);
    if(leitura_1){
      estado = 5;
    }
    break;

    case 4:
    digitalWrite(motor_l, 1);
    digitalWrite(motor_r, 0);
    bool leitura_2 = digitalRead(pin_sensor2);
    if(leitura_2){
      estado = 6;
    }
    break;

    case 5:
    digitalWrite(motor_l, 0);
    digitalWrite(motor_r, 0);
    contagem_alta++;
    estado = 1;
    tempo_ant = millis();
    break;

    case 6:
    digitalWrite(motor_l, 0);
    digitalWrite(motor_r, 0);
    contagem_baixa++;
    estado = 1;
    tempo_ant = millis();
    break;

    default: 
    estado = 0;
    digitalWrite(motor_l, 0);
    digitalWrite(motor_r, 0);
  }
}