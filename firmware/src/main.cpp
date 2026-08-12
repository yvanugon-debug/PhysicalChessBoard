#include <Arduino.h>

// put function declarations here:


void setup() {
  // put your setup code here, to run once:
  pinMode(2, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(2,HIGH);
  delay(500);
  digitalWrite(2,0);
  delay(1000);
}

// put function definitions here:
