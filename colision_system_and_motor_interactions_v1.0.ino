#include <AFMotor.h>

// Front sensors (left, centre,and right front)
const int trigPin1 = 2;
const int echoPin1 = 3;
const int trigPin2 = 4;
const int echoPin2 = 5;

// Rear sensor (centre rear)
const int trigPin4  = 8;
const int echoPin4 = 9;

long duration1, duration2, duration3, duration4;
int distance1, distance2, distance3, distance4;

AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

const int ledbutton = 13; // the pin that the LED of push button is connected to
const int resetbutton = 10; // the pin that the reset button is connected to
boolean obstacleDetected = false;
boolean movementhalt = false;
boolean flashing = false;

void setup() {
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(trigPin3, OUTPUT);
  pinMode(echoPin3, INPUT);
  pinMode(trigPin4, OUTPUT);
  pinMode(echoPin4, INPUT);
  Serial.begin(9600);
  
  motor1.setSpeed(255);
  motor2.setSpeed(255);
  motor3.setSpeed(255);
  motor4.setSpeed(255);

  pinMode(ledbutton, OUTPUT);
  pinMode(resetbutton, INPUT_PULLUP); // use the internal pull-up resistor for the button
}

void loop() {
  // Trigger the front ultrasound sensors
  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin1, LOW);
  duration1 = pulseIn(echoPin1, HIGH);
  distance1 = duration1 / 58;
  
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  duration2 = pulseIn(echoPin2, HIGH);
  distance2 = duration2 / 58;
  
  digitalWrite(trigPin3, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin3, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin3, LOW);
  duration3 = pulseIn(echoPin3, HIGH);
  distance3 = duration3 / 58;
  
  // Trigger the rear ultrasound sensor
  digitalWrite(trigPin4, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin4, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin4, LOW);
  duration4 = pulseIn(echoPin4, HIGH);
  distance4 = duration4 / 58;

  // Print the distances to the Serial Monitor
  Serial.print("Front Distance 1 (LEFT): ");
  Serial.print(distance1);
  Serial.println(" cm");
  Serial.print("Front Distance 2 (CENTRE): ");
  Serial.print(distance2);
  Serial.println(" cm");
  Serial.print("Front Distance 3 (RIGHT): ");
  Serial.print(distance3);
  Serial.println(" cm");
  Serial.print("Rear Distance: ");
  Serial.print(distance4);
  Serial.println(" cm");

  if (distance1 > 2 & distance1 < 10 || distance2 > 2 & distance2 < 10 || distance3 > 2 & distance3 < 10  {
  // Check if there is an obstacle within 2cm and unit needs to halt
  if (distance1 < 2 || distance2 < 2 || distance3 < 2 || distance4 < 2) {
    if (!obstacleDetected) {
      obstacleDetected = true;
      motorhalt = true;
      flashing = true
  digitalWrite(ledbutton, HIGH); // turn on the LEDbutton
  motor1.run(RELEASE); // stop the motors
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
} else {
if (obstacleDetected) {
obstacleDetected = false;
flashing = false;
digitalWrite(ledPin, LOW); // turn off the LED
}
motor1.run(FORWARD); // move the motors forward
