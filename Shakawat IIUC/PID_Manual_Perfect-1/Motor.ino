//motor function
void motor(int a, int b) {
  if (a > 0) {
    digitalWrite(lmf, 1);
    digitalWrite(lmb, 0);
  } else {
    a = -(a);
    digitalWrite(lmf, 0);
    digitalWrite(lmb, 1);
  }
  if (b > 0) {
    digitalWrite(rmf, 1);
    digitalWrite(rmb, 0);
  } else {
    b = -(b);
    digitalWrite(rmf, 0);
    digitalWrite(rmb, 1);
  }

  if (a > 150) a = 150;
  if (b > 150) b = 150;

  analogWrite(lms, a);
  analogWrite(rms, b);
}

void motor_check() {
  motor(250, 250);
  delay(3000);
  motor(-250, -250);
  delay(3000);
  motor(0,0);
}

void brake() {
  motor(-250, -250);
  delay(brake_time);
  motor(0, 0);
  delay(50);
}