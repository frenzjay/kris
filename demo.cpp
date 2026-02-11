#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;
const int sensorPin = 7;

Servo myServo;
long duration;
int distance;
int sensorState; 

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(sensorPin, INPUT);
  
  myServo.attach(servoPin);
  myServo.write(90);
  Serial.println("+1");
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  
  if (distance > 0 && distance < 15) {
    Serial.println("Trash, analyzing density");
    delay(2000);
    sensorState = digitalRead(sensorPin);
    
    if (sensorState == LOW) { 
      Serial.println("Malata");
      myServo.write(45);
      delay(3000);
    } 
    else {
      Serial.println("Di-Malata");
      myServo.write(135);
      delay(3000);
    }
    myServo.write(90);
    delay(1000);
  }
}
