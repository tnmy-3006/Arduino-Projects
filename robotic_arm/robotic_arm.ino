#include <Servo.h>

Servo gripperServo;
Servo forwardServo;
Servo upDownServo;
Servo rotationServo;

const int joy1X = A0;
const int joy1Y = A1;
const int joy2X = A2;
const int joy2Y = A3;

const int gripperPin = 5;
const int forwardPin = 6;
const int upDownPin = 9;
const int rotationPin = 10;

int gripperPos = 90;
int forwardPos = 90;
int upDownPos = 90;
int rotationPos = 90;

int prevGripperPos = 90;
int prevForwardPos = 90;
int prevUpDownPos = 90;
int prevRotationPos = 90;

const int joystickCenter = 518;
const int threshold = 20;

const int stepSize = 1;
const int delayTime = 5;

void setup() {
  gripperServo.attach(gripperPin);
  forwardServo.attach(forwardPin);
  upDownServo.attach(upDownPin);
  rotationServo.attach(rotationPin);

  gripperServo.write(gripperPos);
  forwardServo.write(forwardPos);
  upDownServo.write(upDownPos);
  rotationServo.write(rotationPos);

  Serial.begin(9600);
}

void loop() {
  int joy1XVal = analogRead(joy1X);
  int joy1YVal = analogRead(joy1Y);
  int joy2XVal = analogRead(joy2X);
  int joy2YVal = analogRead(joy2Y);

  if (abs(joy1YVal - joystickCenter) > threshold) {
    int targetGripper = map(joy1YVal, 0, 1023, 0, 180);
    gripperPos = smoothMove(gripperPos, targetGripper, stepSize);
  }
  if (gripperPos != prevGripperPos) {
    gripperServo.write(gripperPos);
    prevGripperPos = gripperPos;
    Serial.print("Gripper: ");
    Serial.println(gripperPos);
  }

  if (abs(joy1XVal - joystickCenter) > threshold) {
    int targetForward;
    if (joy1XVal > joystickCenter + 10) {
      targetForward = map(joy1XVal, joystickCenter, 1023, 90, 180);
    } else {
      targetForward = map(joy1XVal, joystickCenter, 0, 90, 0);
    }
    forwardPos = smoothMove(forwardPos, targetForward, stepSize);
  }
  if (forwardPos != prevForwardPos) {
    forwardServo.write(forwardPos);
    prevForwardPos = forwardPos;
    Serial.print("Forward/Reverse: ");
    Serial.println(forwardPos);
  }

  if (abs(joy2XVal - joystickCenter) > threshold) {
    int targetRotation = map(joy2XVal, 0, 1023, 0, 180);
    rotationPos = smoothMove(rotationPos, targetRotation, stepSize);
  }
  if (rotationPos != prevRotationPos) {
    rotationServo.write(rotationPos);
    prevRotationPos = rotationPos;
    Serial.print("Rotation: ");
    Serial.println(rotationPos);
  }

  if (abs(joy2YVal - joystickCenter) > threshold) {
    int targetUpDown;
    if (joy2YVal > joystickCenter + 10) {
      targetUpDown = map(joy2YVal, joystickCenter, 1023, 90, 180);
    } else {
      targetUpDown = map(joy2YVal, joystickCenter, 0, 90, 0);
    }
    upDownPos = smoothMove(upDownPos, targetUpDown, stepSize);
  }
  if (upDownPos != prevUpDownPos) {
    upDownServo.write(upDownPos);
    prevUpDownPos = upDownPos;
    Serial.print("Up/Down: ");
    Serial.println(upDownPos);
  }

  Serial.print("Joy1 X: ");
  Serial.print(joy1XVal);
  Serial.print(" | Joy1 Y: ");
  Serial.print(joy1YVal);
  Serial.print(" | Joy2 X: ");
  Serial.print(joy2XVal);
  Serial.print(" | Joy2 Y: ");
  Serial.println(joy2YVal);

  delay(20);
}

int smoothMove(int currentPos, int targetPos, int step) {
  if (currentPos < targetPos) {
    currentPos += step;
    if (currentPos > targetPos) currentPos = targetPos;
  } else if (currentPos > targetPos) {
    currentPos -= step;
    if (currentPos < targetPos) currentPos = targetPos;
  }
  delay(delayTime);
  return currentPos;
}
