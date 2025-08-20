int button_state() {
  int cl = 0;
p:  int t = 0;
  if (digitalRead(button) == 0) {
    digitalWrite(led1, HIGH);
    while (digitalRead(button) == 0) {
      delay(1); t++;
    }
    digitalWrite(led1, LOW);
    if (t > 5) {
      t = 0; cl++;
      while (digitalRead(button) == HIGH) {
        delay(1); t++;
        if (t > 1000) return cl;
      }
      goto p;
    }
  }
  return cl;
}

void button_status() {
  bt = button_state();
  }
