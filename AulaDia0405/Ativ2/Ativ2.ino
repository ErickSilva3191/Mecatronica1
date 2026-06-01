const int bt1 = 2;
#include <Ultrasonic.h>
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
const int led4 = 11;

Ultrasonic ultrasonic(12, 13);
int distance;

void setup() {
  Serial.begin(9600);
  pinMode(bt1, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);  
}

void loop() {
  // Pass INC as a parameter to get the distance in inches
  distance = ultrasonic.read();
  bool l1 = digitalRead(bt1);
  
  Serial.print("Distance in CM: ");
  Serial.println(distance);
  delay(1000);
  if (l1 == LOW){
    if (distance<25){
      digitalWrite(led1, HIGH);}
    else if (distance<50){
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);}
    else if (distance<75){
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      digitalWrite(led3, HIGH);}
    else{
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      digitalWrite(led3, HIGH);
      digitalWrite(led4, HIGH);
    }
  }
}