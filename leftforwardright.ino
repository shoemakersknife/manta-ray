// left turn, then forward, then right turn

#include <Servo.h>
#include <math.h>

const int MOTORS_PER_SIDE = 3;

Servo leftServos[MOTORS_PER_SIDE];
Servo rightServos[MOTORS_PER_SIDE];

int leftPins[MOTORS_PER_SIDE]  = {3, 6, 10};
int rightPins[MOTORS_PER_SIDE] = {5, 9, 11};

// Swimming parameters
float waveSpeed = 0.08;
float phaseShift = 0.9;

int centerAngle = 90;
int amplitude = 35;

float waveCounter = 0;

// Turning parameters
int turnAmplitude = 15;

// Function declarations
void swimForward(int duration);
void turnLeft(int duration);
void turnRight(int duration);
void swim(int duration, float leftAmplitude, float rightAmplitude);

void setup() {
  for (int i = 0; i < MOTORS_PER_SIDE; i++) {
    leftServos[i].attach(leftPins[i]);
    rightServos[i].attach(rightPins[i]);

    leftServos[i].write(centerAngle);
    rightServos[i].write(centerAngle);
  }
}

void loop() {

  // 1. Turn LEFT
  turnLeft(2000);

  delay(500);

  // 2. Turn RIGHT
  turnRight(2000);

  delay(500);

  // 3. Swim FORWARD
  swimForward(5000);

  delay(500);
}


// --------------------------------
// FORWARD SWIMMING
// --------------------------------

void swimForward(int duration) {

  swim(duration, amplitude, amplitude);

}


// --------------------------------
// LEFT TURNING
// --------------------------------

void turnLeft(int duration) {

  // Reduce left wing propulsion
  // Increase right wing propulsion

  swim(duration,
       amplitude - turnAmplitude,
       amplitude + turnAmplitude);

}


// --------------------------------
// RIGHT TURNING
// --------------------------------

void turnRight(int duration) {

  // Increase left wing propulsion
  // Reduce right wing propulsion

  swim(duration,
       amplitude + turnAmplitude,
       amplitude - turnAmplitude);

}


// --------------------------------
// MAIN SWIMMING ENGINE
// --------------------------------

void swim(int duration,
          float leftAmplitude,
          float rightAmplitude) {

  unsigned long startTime = millis();

  while (millis() - startTime < duration) {

    for (int i = 0; i < MOTORS_PER_SIDE; i++) {

      float angleRad = waveCounter - (i * phaseShift);

      float waveValue = sin(angleRad);

      // Left wing
      int leftTarget =
        centerAngle + (waveValue * leftAmplitude);

      leftServos[i].write(leftTarget);


      // Right wing
      int rightTarget =
        centerAngle - (waveValue * rightAmplitude);

      rightServos[i].write(rightTarget);
    }

    waveCounter += waveSpeed;

    delay(30);
  }
}

