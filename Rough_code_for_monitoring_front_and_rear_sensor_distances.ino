// Front sensors
//left
const int trigPin1 = 2;
const int echoPin1 = 3;
//right
const int trigPin2 = 4;
const int echoPin2 = 5;

// Rear sensor
const int trigPin3 = 6;
const int echoPin3 = 7;

long duration1, duration2, duration3;
int distance1, distance2, distance3;

void setup() {
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(trigPin3, OUTPUT);
  pinMode(echoPin3, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Front ultrasound sensors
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

  //The rear ultrasound sensor
  digitalWrite(trigPin3, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin3, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin3, LOW);
  duration3 = pulseIn(echoPin3, HIGH);
  distance3 = duration3 / 58;


  // Prints the distances
  Serial.print("Front Left Distance 1: ");
  Serial.print(distance1);
  Serial.println(" cm");
  Serial.print("Front Right Distance 2: ");
  Serial.print(distance2);
  Serial.println(" cm");
  Serial.print("Rear Distance: ");
  Serial.print(distance3);
  Serial.println(" cm");
  
  delay(100);
}
