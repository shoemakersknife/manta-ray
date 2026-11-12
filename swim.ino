// Note that this control algorithm may be changed as the robot becomes assembled
// Three motors for each wing, synchronized to create undulation

#include <Servo.h>

const int MOTORS_PER_SIDE = 3;

Servo leftServos[MOTORS_PER_SIDE];
Servo rightServos[MOTORS_PER_SIDE];

int leftPins[MOTORS_PER_SIDE]  = {3, 6, 10};  
int rightPins[MOTORS_PER_SIDE] = {5, 9, 11};  

float waveSpeed = 0.08;
float phaseShift = 0.9;
int centerAngle = 90;
int amplitude = 35;

float waveCounter = 0;

void setup() {
  for (int i = 0; i < MOTORS_PER_SIDE; i++) {
    leftServos[i].attach(leftPins[i]);
    rightServos[i].attach(rightPins[i]);
    leftServos[i].write(centerAngle);
    rightServos[i].write(centerAngle);
  }
}

void loop() {
  for (int i = 0; i < MOTORS_PER_SIDE; i++) {
    
    float angleRad = waveCounter - (i * phaseShift); 

    float waveValue = sin(angleRad);
    

    int leftTarget = centerAngle + (waveValue * amplitude);
    leftServos[i].write(leftTarget);
    
    int rightTarget = centerAngle - (waveValue * amplitude);
    rightServos[i].write(rightTarget);
  }

  waveCounter += waveSpeed;
  delay(30);
}
