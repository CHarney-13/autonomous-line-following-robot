#include <AFMotor.h>

// Front sensors (left, centre,and right front)
const int trigPin1 = 30;
const int echoPin1 = 31;
const int trigPin2 = 32;
const int echoPin2 = 33;

// Rear sensor (centre rear)
const int trigPin3  = 34;
const int echoPin3 = 35;

long duration1, duration2, duration3;
int distance1, distance2, distance3;
int resetpressed = true;

AF_DCMotor motorFrontLeft(1);
AF_DCMotor motorFrontRight(2);
AF_DCMotor motorRearLeft(3);
AF_DCMotor motorRearRight(4);

const int powerindicator = 41; //the pin the powerindicator is connected to
const int alarm = 39; // the pin that the LED of push button and buzzer are connected to
const int resetbutton = 37; // the pin that the reset button is connected to
boolean obstacleDetected = false;
boolean motorhalt = false;

void setup() {
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(trigPin3, OUTPUT);
  pinMode(echoPin3, INPUT);

  Serial.begin(9600);
  

  pinMode (powerindicator, OUTPUT);
  digitalWrite(powerindicator, HIGH);
 
  pinMode(alarm, OUTPUT);
  digitalWrite(alarm, HIGH);
  delay(3000);
  digitalWrite(alarm, LOW); //indicates to oporatator that the unit is about to become live
  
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
  
  
  // Trigger the rear ultrasound sensor
  digitalWrite(trigPin3, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin3, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin3, LOW);
  distance3 = pulseIn(echoPin3, HIGH);
  distance3 = duration3 / 58;

  // Print the distances to the Serial Monitor
  Serial.print("Front Distance 1 (LEFT): ");
  Serial.print(distance1);
  Serial.println(" cm");
  Serial.print("Front Distance 2 (RIGHT): ");
  Serial.print(distance2);
  Serial.println(" cm");
  Serial.print("Rear Distance: ");
  Serial.print(distance3);
  Serial.println(" cm");

if (distance1 > 15 & distance2 > 15 & distance3 > 15) //this is the criteria for no obstical detected
{
obstacleDetected = false;
motorhalt = false;
}

if (distance1 > 10 & distance1 < 15 || distance2 > 10 & distance2 < 15 || distance3 > 10 & distance3 < 15 )
// Check if there is an obstacle within 10cm and 15cm, if true, unit will begin to be but will not be halted 
{
obstacleDetected = true;
motorhalt = false;
}
 
if (distance1 < 6 || distance2 < 6 || distance3 < 6)
// Checks if there is an obstacle within 6cm , if true, unit will begin to be beep and motors will halted
{
obstacleDetected = true;
motorhalt = true;
resetpressed = false;
}
  
if (!obstacleDetected || !motorhalt)//if obstical is detected and unit needs to stop 
{ 
resetpressed = false;
digitalWrite(alarm, HIGH); // turn on the LED indicator and buzzer 
motorFrontLeft.run(RELEASE); // stop the motors
motorFrontRight.run(RELEASE);
motorRearLeft.run(RELEASE);
motorRearRight.run(RELEASE);
}

if (!obstacleDetected || motorhalt || !resetpressed)//if obstacle is detected but not close enough to stop 
{ 
digitalWrite(alarm, HIGH); 
delay(2000);
digitalWrite(alarm,LOW);

motorFrontLeft.run(FORWARD); // move the motors forward
motorFrontRight.run(FORWARD);
motorRearLeft.run(FORWARD);
motorRearRight.run(FORWARD);
delay(1000);
}

if(obstacleDetected || motorhalt || !resetpressed)//if no obstical is detected
{ 
digitalWrite(alarm, LOW);
motorFrontLeft.setSpeed(250);
motorFrontLeft.run(FORWARD);
motorFrontRight.setSpeed(250);
motorFrontRight.run(FORWARD);
motorRearLeft.setSpeed(250);
motorRearLeft.run(FORWARD);
motorRearRight.setSpeed(250);
motorRearRight.run(FORWARD);
delay(2000);
}
  }
