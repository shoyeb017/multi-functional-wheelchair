// Organized from the supplied testing.ino; original logic retained.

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
