//PID_FOLLOW function
void PID_FOLLOW() {
  digitalWrite(led2, LOW);
  //blink led12
  for (int i = 0; i < 7; ++i) {
    digitalWrite(led1, HIGH);
    delay(100);
    digitalWrite(led1, LOW);
    delay(100);
  }

  while (1) {
    PID_reading();
    if (sum == 0) {
      delay(50);
      if (turn != 's') {
        if (turn == 'r') {
          motor(tsp, -tsp);
          digitalWrite(led1, HIGH);
          digitalWrite(led2, LOW);
        } else {
          motor(-tsp, tsp);
          digitalWrite(led2, HIGH);
          digitalWrite(led1, LOW);
        }
        while (!s[3] && !s[4]) PID_reading();
        (turn == 'r') ? motor(-tsp, tsp) : motor(tsp, -tsp);
        delay(turn_brake);
        digitalWrite(led1, LOW);
        digitalWrite(led2, LOW);
      }
    }

    PID_reading();

    error = center_point - avg;
    PID = error * kp + kd * (error - last_error);
    last_error = error;

    rmotor = rbase - PID;
    lmotor = lbase + PID;
    motor(lmotor, rmotor);

    if (s[7] == 0 && s[0] == 1) turn = 'r';
    if (s[7] == 1 && s[0] == 0) turn = 'l';

    else if (sum == 8) {
      delay(100);
      PID_reading();
      if (sum == 8) {
        brake();
        motor(0, 0);
        digitalWrite(led2, HIGH);
        delay(1000);
        digitalWrite(led2, LOW);
        while (sum == 8) PID_reading();
      } else if (sum == 0) turn = 'r';
    }
  }
}