// Organized from the supplied testing.ino; original logic retained.

void right() {
  analogWrite(motor1pin1, 0);
  analogWrite(motor1pin2, 160);
  analogWrite(motor2pin1, 160);
  analogWrite(motor2pin2, 0);
  Serial.println("left");
}

void left() {
  analogWrite(motor1pin1, 160);
  analogWrite(motor1pin2, 0);
  analogWrite(motor2pin1, 0);
  analogWrite(motor2pin2, 160);
  Serial.println("right");
}

void forward() {
  analogWrite(motor1pin1, 160);
  analogWrite(motor1pin2, 0);
  analogWrite(motor2pin1, 160);
  analogWrite(motor2pin2, 0);
  Serial.println("forward");
}

void backward1() {
  analogWrite(motor1pin1, 0);
  analogWrite(motor1pin2, 160);
  analogWrite(motor2pin1, 0);
  analogWrite(motor2pin2, 160);
}

void backward() {

  analogWrite(motor1pin1, 0);
  analogWrite(motor1pin2, 160);
  analogWrite(motor2pin1, 0);
  analogWrite(motor2pin2, 160);
  Serial.println("backward");
  delay(500);

  int distFront = distancef();
  int distRight = distancer();
  int distLeft = distancel();
  int distBack = distanceb();

  // if(distBack > 20)
  {
    if (distLeft > 20)
    {
      left();
      delay(1300);
    }
    else if (distRight > 20)
    {
      right();
      delay(1300);
    }
    else if (distLeft < 20 && distRight < 20 && distBack > 20)
    {
      backward();
      delay(100);
    }
  }
}

void stop() {
  analogWrite(motor1pin1, 0);
  analogWrite(motor1pin2, 0);
  analogWrite(motor2pin1, 0);
  analogWrite(motor2pin2, 0);
}
