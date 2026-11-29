// Organized from the supplied testing.ino; original logic retained.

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
