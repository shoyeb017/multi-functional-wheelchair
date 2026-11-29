// Organized from the supplied testing.ino; original logic retained.

void check() {
  if (Serial.available() > 0) {
    bt = Serial.read();
    Serial.println(bt);

    if (bt == 'W' || bt=='w' ) {
      flag = 0;
    }
    if (bt == 'V' || bt=='v') {
      flag = 2;
    }
    if (bt == 'X' || bt=='x') {
      flag = 3;
    }
  }
}

void control() {
  if (Serial.available() > 0) {

    bt = Serial.read();
    Serial.println(bt);
    //if (Serial.available()) Serial.write(Serial.read());
    switch (bt) {
    case 'F':
      forward();
      break;
    case 'B':
      analogWrite(motor1pin1, 0);
      analogWrite(motor1pin2, 160);
      analogWrite(motor2pin1, 0);
      analogWrite(motor2pin2, 160);
      break;
    case 'R':
      right();
      break;
    case 'L':
      left();
      break;
    case 'U':
      flag=1;
      return;
      break;
    case 'u':
      flag=1;
      return;
      break;
    case 'V':
      flag=2;
      return;
      break;
    case 'v':
      flag=2;
      return;
      break;
    case 'X':
      flag=3;
      return;
      break;
    case 'x':
      flag=3;
      return;
      break;
    case 'S':
      stop();
      break;
    default:
      //stop();
      break;
    }
  }
}

void check2() {
  if (Serial.available() > 0) {
    bt = Serial.read();
    Serial.println(bt);

    if (bt == 'W' || bt=='w' ) {
      flag = 0;
    }
    if (bt == 'U' || bt=='u') {
      flag = 1;
    }
    if (bt == 'X' || bt=='x') {
      flag = 3;
    }
  }
}

void check1() {
  if (Serial.available() > 0) {
    bt = Serial.read();
    Serial.println(bt);

    if (bt == 'W' || bt=='w' ) {
      flag = 0;
    }
    if (bt == 'U' || bt=='u') {
      flag = 1;
    }
    if (bt == 'V' || bt=='v') {
      flag = 2;
    }
  }
}
