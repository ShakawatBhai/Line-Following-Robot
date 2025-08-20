#include<EEPROM.h>
//Motor pins
#define rmf 6
#define rmb 5
#define lmf 4
#define lmb 2
//EnA and EnB
#define rms 9  //in1
#define lms 3  //in2

#define sensorNumber 8

int s[sensorNumber], sum = 0;
int position[sensorNumber] = { 1, 2, 3, 4, 5, 6, 7, 8 };
int sensor;
int lbase = 100, rbase = 100;
int lmotor, rmotor;
float avg;
int kp = 50;  //need to be adjusted
int kd = 1000; //need to be adjusted
int PID;
float error, last_error;
char turn;
float center_point = 4.5;

byte path[50];
int mid[sensorNumber], maximum[sensorNumber], minimum[sensorNumber];

//Necessary Delays for tuning the robot
#define turn_brake 90
#define brake_time 20  
#define tsp 100

#define button 12
#define led1 13
#define led2 11
int bt;

void setup() {
  pinMode(lmf, OUTPUT);
  pinMode(lmb, OUTPUT);
  pinMode(rmf, OUTPUT);
  pinMode(rmb, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  Serial.begin(9600);

  for (int i = 0; i < sensorNumber; i++) {
    mid[i] = EEPROM.read(i) * 4;
    maximum[i] = EEPROM.read(i + 8) * 4;
    minimum[i] = EEPROM.read(i + 16) * 4;
    //Serial.println(String(mid[i]) + " " + String(mid[i]) + " " + String(minimum[i]));
  }
  for (int i = 0; i < sensorNumber; i++) {
    Serial.print(String(mid[i]) + ", ");
  }
  Serial.println();
}

void loop() {
  digitalWrite(led2, HIGH);
  button_status();
//upper_button
  if (bt == 1) PID_FOLLOW(); //run
  else if (bt == 2) calibration(); //motor(250, 250);
  else if (bt == 3) digital_reading();
  else if (bt == 4) analog_reading();
}