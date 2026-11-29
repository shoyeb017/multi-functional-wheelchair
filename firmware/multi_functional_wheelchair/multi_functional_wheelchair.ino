// Organized from the supplied testing.ino; original logic retained.
// Educational prototype: review documented control and sensor limitations.
// This edition groups functions into tabs; it does not repair the original behavior.
#include "WheelchairConfig.h"

void setup() {
  Serial.begin(9600);
  pinMode(trigPinfor, OUTPUT);
  pinMode(echoPinfor, INPUT);
  pinMode(trigPinright, OUTPUT);
  pinMode(echoPinright, INPUT);
  pinMode(trigPinleft, OUTPUT);
  pinMode(echoPinleft, INPUT);
  pinMode(trigPinback, OUTPUT);
  pinMode(echoPinback, INPUT);
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);

  pinMode(joyX, INPUT);
  pinMode(joyY, INPUT);
}

void loop() {
  Serial.print("flag: ");
  Serial.println(flag);
  if(flag==0) control();
  if(flag==1)  obstacleAvoidance();
  if(flag==2)  safety();
  if(flag==3)  joystickControl();
}
