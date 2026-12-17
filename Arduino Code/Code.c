// Ultrasonic 
#define TRIG 11
#define ECHO 12
 
// IR Sensors 
#define IR_RIGHT 2
#define IR_LEFT 3
 
// Motor Driver L298N 
#define ENA 5
#define IN1 7
#define IN2 8
 
#define ENB 6
#define IN3 9
#define IN4 10
 
#define MOTOR_SPEED 130
 
long readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(3);
 
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
 

  long duration = pulseIn(ECHO, HIGH, 25000);
 
  if (duration == 0) {
    return 999; 
  }
 
  return duration * 0.0343 / 2;
}
 
void setMotors(int rightSpeed, int leftSpeed) {
 
  if (rightSpeed > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  else if (rightSpeed < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
 
  if (leftSpeed > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (leftSpeed < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
 
  analogWrite(ENA, abs(rightSpeed));
  analogWrite(ENB, abs(leftSpeed));
}
 
void stopRobot() {
  setMotors(0, 0);
}
 
void setup() {
 
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
 
  pinMode(IR_RIGHT, INPUT);
  pinMode(IR_LEFT, INPUT);
 
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
 
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
 
  Serial.begin(9600);
 
  stopRobot();
}
 

void loop() {
 
  long distance = readDistance();
 
  Serial.print("Distance: ");
  Serial.println(distance);
 
  if (distance >= 5 && distance <= 50) {
 
    setMotors(MOTOR_SPEED, MOTOR_SPEED);
 
  }
}
 
  else {
 
    int rightIR = digitalRead(IR_RIGHT);
    int leftIR = digitalRead(IR_LEFT);
 
    if (rightIR == LOW && leftIR == HIGH) {
 
      setMotors(-MOTOR_SPEED, MOTOR_SPEED);
 
    }
 
    else if (leftIR == LOW && rightIR == HIGH) {
 
      setMotors(MOTOR_SPEED, -MOTOR_SPEED);
 
    }
 
    else {
 
      stopRobot();
 
    }
  }
 
  delay(30);
