#include <Arduino.h>

///////////////////////////
#define BLYNK_TEMPLATE_ID "TMPL62u7KmDom"
#define BLYNK_TEMPLATE_NAME "Remote control car"
#define BLYNK_AUTH_TOKEN "1WCG8dB1QeqymeGlpD8bfaRT2VLoYBcn"
///////////////////////////

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// WiFi
char ssid[] = "ImyourJay";
char pass[] = "aleecha0909";

// Motor pins (example for L298N / TB6612FNG)
int ENA = 25; // PWM Left Motor
int IN1 = 26; // Left forward
int IN2 = 27; // Left backward

int ENB = 14; // PWM Right Motor
int IN3 = 12; // Right forward
int IN4 = 13; // Right backward

// Variables for joystick
int x = 0;  // -100 to +100
int y = 0;  // -100 to +100

void setup() {
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

// Control function
void setMotor(int EN, int IN1, int IN2, int speed) {
  if (speed > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(EN, speed);
  } else if (speed < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(EN, -speed);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(EN, 0);
  }
}

// Function to drive motors
void driveRobot(int x, int y) {
  int leftMotor = y + x;   // mix forward/backward + turn
  int rightMotor = y - x;

  // Limit speed
  leftMotor = map(leftMotor, -200, 200, -255, 255);
  rightMotor = map(rightMotor, -200, 200, -255, 255);

  setMotor(ENA, IN1, IN2, leftMotor);
  setMotor(ENB, IN3, IN4, rightMotor);

  Serial.print("L: "); Serial.print(leftMotor);
  Serial.print(" R: "); Serial.println(rightMotor);
}

// Joystick handler
BLYNK_WRITE(V0) {
  x = param[0].asInt();  // X axis (-100 to 100)
  driveRobot(x, y);
}
BLYNK_WRITE(V1) {
  y = param[0].asInt();  // Y axis (-100 to 100)
  driveRobot(x, y);
}

void loop() {
  Blynk.run();
}
