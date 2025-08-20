//pid sensor reading
void PID_reading() {
  sensor = 0;
  sum = 0;
  for (byte i = 0; i < sensorNumber; i++) {
    s[i] = analogRead(i);
    (s[i] > mid[i]) ? s[i] = 1 : s[i] = 0;  //this line converts analog value into digital
    sensor += s[i] * position[i];
    sum += s[i];
  }
  if (sum) avg = sensor / sum;  //average value
}


void calibration() {
  for (int i = 0; i < sensorNumber; i++) {
    maximum[i] = 0;
    minimum[i] = 1023;
  }
  motor(100, -100);
  for (int i = 0; i < 5000; i++) {
    for (int i = 0; i < sensorNumber; i++) {
      s[i] = analogRead(i);
      maximum[i] = max(maximum[i], s[i]);
      minimum[i] = min(minimum[i], s[i]);
    }
  }
  motor(0, 0);
  for (int i = 0; i < sensorNumber; i++) {
    mid[i] = (maximum[i] + minimum[i]) / 2;
    EEPROM.write(i, mid[i] / 4);
    delay(10);
    EEPROM.write(i + 8, maximum[i] / 4);
    delay(10);
    EEPROM.write(i + 16, minimum[i] / 4);
    delay(10);
  }
}

void analog_reading() {
  while (1) {
    for (int i = 7; i >= 0; i--) {
      s[i] = analogRead(i);
      Serial.print(String(s[i]) + " ");
    }
    Serial.println();

    digitalWrite(led2, LOW);
    digitalWrite(led2, HIGH);
    delay(50);
    digitalWrite(led2, LOW);
    delay(50);
  }
}

void digital_reading() {
  while (1) {
    PID_reading();
    for (int i = 7; i >= 0; i--)
      Serial.print(String(s[i]) + " ");
    Serial.println(sensor);

    digitalWrite(led2, LOW);
    digitalWrite(led2, HIGH);
    delay(50);
    digitalWrite(led2, LOW);
    delay(50);
  }
}
