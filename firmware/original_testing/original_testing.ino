int ledPin = 13;
int trigPinfor = 4;
int echoPinfor = 2;
int trigPinright = 8;
int echoPinright = 7;
int trigPinleft = 11;
int echoPinleft = 10;
int trigPinback = 13;
int echoPinback = 12;

int motor1pin1 = 3;
int motor1pin2 = 5;
int motor2pin1 = 6;
int motor2pin2 = 9;

int joyX = A0;
int joyY = A1;


char bt = ' '; // Initialize bt to some default value
int flag = 0;

int durationf, durationr, durationl, durationb;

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

int distancef() {
  digitalWrite(trigPinfor, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPinfor, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPinfor, LOW);
  durationf = pulseIn(echoPinfor, HIGH);
  return (durationf / 2) / 29.1;
}

int distancer() {
  digitalWrite(trigPinright, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPinright, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPinright, LOW);
  durationr = pulseIn(echoPinright, HIGH);
  return (durationr / 2) / 29.1;
}

int distancel() {
  digitalWrite(trigPinleft, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPinleft, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPinleft, LOW);
  durationl = pulseIn(echoPinleft, HIGH);
  return (durationl / 2) / 29.1;
}

int distanceb() {
  digitalWrite(trigPinback, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPinback, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPinback, LOW);
  durationb = pulseIn(echoPinback, HIGH);
  return (durationb / 2) / 29.1;
}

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

void obstacleAvoidance() {
  unsigned long previousMillis = millis();
  const long interval = 1;

  while (flag == 1) {

                  for(int i=0;i<500;i++) check();

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      check();
    }

    int distFront = distancef();
                  for(int i=0;i<500;i++) check();
    int distRight = distancer();
                  for(int i=0;i<500;i++) check();
    int distLeft = distancel();
                  for(int i=0;i<500;i++) check();
    int distBack = distanceb();
                  for(int i=0;i<500;i++) check();
    // Print distances
    Serial.print("Front: ");
    Serial.print(distFront);
    Serial.print("      Right: ");
    Serial.print(distRight);
    Serial.print("      Left: ");
    Serial.print(distLeft);
    Serial.print("      Back: ");
    Serial.println(distBack);

    if (distFront < 25) {
                 for(int i=0;i<500;i++) check();
      stop();
                 for(int i=0;i<500;i++) check();
      delay(500);
                 for(int i=0;i<500;i++) check();

      if (distLeft > 25) {
                 for(int i=0;i<500;i++) check();
        left();
                 for(int i=0;i<500;i++) check();
        delay(750);
                 for(int i=0;i<500;i++) check();

      } else if (distRight > 25) {
                 for(int i=0;i<500;i++) check();
        right();
                 for(int i=0;i<500;i++) check();
        delay(750);
                 for(int i=0;i<500;i++) check();

      } else if (distLeft < 25 && distRight < 25 && distBack > 25) {
                 for(int i=0;i<500;i++) check();
        backward();
                 for(int i=0;i<500;i++) check();
        delay(500);
                 for(int i=0;i<500;i++) check();
      }
    } else {
                 for(int i=0;i<500;i++) check();
      forward();
                 for(int i=0;i<500;i++) check();
    }
    for(int i=0;i<500;i++) check();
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


void safety() {
unsigned long previousMillis = millis();
  const long interval = 100; // Set a suitable interval for distance measurement

  while (flag == 2) {

    for(int i=0;i<500;i++) check2();
    
    if (Serial.available() > 0) {
      for(int i=0;i<500;i++) check2();
      bt = Serial.read();
      Serial.println(bt);
    }
    for(int i=0;i<500;i++) check2();

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;

      for(int i=0;i<500;i++) check2();
      int distFront = distancef();
      for(int i=0;i<500;i++) check2();
      int distRight = distancer();
      for(int i=0;i<500;i++) check2();
      int distLeft = distancel();
      for(int i=0;i<500;i++) check2();
      int distBack = distanceb();
      for(int i=0;i<500;i++) check2();

      if (bt == 'F') {
        if (distFront >= 20) {
          forward();
        } else {
          stop();
        }
      } else if (bt == 'B') {
        if (distBack >= 20) {
          backward1();
        } else {
          stop();
        }
      } else if (bt == 'R') {
        if (distRight >= 20) {
          right();
        } else {
          stop();
        }
      } else if (bt == 'L') {
        if (distLeft >= 20) {
          left();
        } else if (bt == 'W' || bt == 'w') {
        flag = 0;
        return;
      } else if (bt == 'U' || bt == 'u') {
        flag = 1;
        return;
      } else if (bt == 'X' || bt == 'x') {
        flag = 3;
        return;
      } else {
          stop();
        }
      }else {
        stop();
      }
      for(int i=0;i<500;i++) check2();
      check2();
    }
  }
}


void safety1() {
    if (Serial.available() > 0) {
      bt = Serial.read();
      Serial.println(bt);

      int distFront = distancef();
      int distRight = distancer();
      int distLeft = distancel();
      int distBack = distanceb();

      Serial.print(distFront);
      Serial.print("  ");
      Serial.print(distRight);
      Serial.print("  ");
      Serial.print(distLeft);
      Serial.print("  ");
      Serial.print(distBack);
      Serial.println("  ");

      if (bt == 'F') {
        if (distFront >= 20) {
          forward();
        } else stop();
      } else if (bt == 'B') {
        if (distBack >= 20) {
          backward1();
        } else stop();
      } else if (bt == 'R') {
        if (distRight >= 20) {
          right();
        } else stop();
      } else if (bt == 'L') {
        if (distLeft >= 20) {
          left();
        } else stop();
      } else {
        
      }

      delay(100);
    }

    check2();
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

void joystickControl() {
  check1();
int x_data = analogRead(A0);
 int y_data = analogRead(A1);

int threshold = 100;
check1();
if((y_data<10 && x_data<10) || (y_data>700 && x_data>700)){
  stop();
} else if (y_data > 700) {
    forward();
  } else if (y_data <  100) {
    backward1();
  } else if (x_data <  100) {
    left();
  } else if (x_data > 700) {
    right();
  } else {
    stop();
  }
check1();
 Serial.print("x_data:");
 Serial.print(x_data);
 Serial.print("\t");
 Serial.print("y_data:");
 Serial.print(y_data);
 Serial.println("\t");

 delay(100);

 check1();
}

void loop() {
  Serial.print("flag: ");
  Serial.println(flag);
    if(flag==0) control();
    if(flag==1)  obstacleAvoidance();
    if(flag==2)  safety();
    if(flag==3)  joystickControl();
}
