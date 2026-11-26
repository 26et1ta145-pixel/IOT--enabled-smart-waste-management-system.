// Eazytronic.com - Ultrasonic sensor controlling a servo
#include <Servo.h>

Servo s1;

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 5;
const int thresholdCm = 15;

long duration;
int distanceCm;
int distanceInch;

void setup() {
  Serial.begin(9600);
  s1.attach(servoPin);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  s1.write(0);  // start in a known position
}

void loop() {
  // Send a 10 µs trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Timeout of 30 ms (~5 m range) so it never hangs
  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    // No echo received: out of range or sensor not connected
    Serial.println("No echo - out of range");
    s1.write(0);
    delay(200);
    return;
  }

  distanceCm = duration * 0.034 / 2;
  distanceInch = duration * 0.0133 / 2;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.print(" cm / ");
  Serial.print(distanceInch);
  Serial.println(" in");

  if (distanceCm < thresholdCm) {
    s1.write(90);
  } else {
    s1.write(0);
  }

  delay(200);
}