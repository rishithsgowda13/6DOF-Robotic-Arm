#include <Servo.h>

Servo base, shoulder, elbow, wristP, wristR, gripper;

int pBase=90, pShdr=90, pElbow=90, pWP=90, pWR=90, pGrip=20;
char activeCommand = ' '; 
unsigned long lastMoveTime = 0;
int stepDelay = 52; 

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(50);
  base.attach(3); shoulder.attach(5); elbow.attach(6);
  wristP.attach(9); wristR.attach(10); gripper.attach(11);
  
  // Home Positions
  base.write(pBase); shoulder.write(pShdr); elbow.write(pElbow);
  wristP.write(pWP); wristR.write(pWR); gripper.write(pGrip);
}

void loop() {
  if (Serial.available() > 0) {
    char in = Serial.read();
    if (in == 'V') {
      int speedPct = constrain(Serial.parseInt(), 1, 100);
      // Map 1-100% to 100ms-5ms delay (higher % = faster speed)
      stepDelay = map(speedPct, 1, 100, 100, 5); 
    } else {
      activeCommand = in; 
    }
  }

  // Handle movement loop
  if (millis() - lastMoveTime > stepDelay) {
    lastMoveTime = millis();
    executeMovement();
  }
}

void executeMovement() {
  switch (activeCommand) {
    case 'A': pShdr = constrain(pShdr + 1, 10, 170); shoulder.write(pShdr); break;
    case 'B': pShdr = constrain(pShdr - 1, 10, 170); shoulder.write(pShdr); break;
    case 'D': pBase = constrain(pBase + 1, 0, 180);  base.write(pBase);     break;
    case 'C': pBase = constrain(pBase - 1, 0, 180);  base.write(pBase);     break;
    case 'w': pElbow = constrain(pElbow + 1, 10, 170); elbow.write(pElbow); break;
    case 's': pElbow = constrain(pElbow - 1, 10, 170); elbow.write(pElbow); break;
    
    // Wrist Pitch (Pin 9)
    case 'u': pWP = constrain(pWP + 1, 10, 170); wristP.write(pWP); break;
    case 'j': pWP = constrain(pWP - 1, 10, 170); wristP.write(pWP); break;
    
    case 'e': pWR = constrain(pWR + 1, 0, 180);  wristR.write(pWR); break;
    case 'r': pWR = constrain(pWR - 1, 0, 180);  wristR.write(pWR); break;
    case 'o': pGrip = constrain(pGrip - 1, 10, 90); gripper.write(pGrip); break;
    case 'c': pGrip = constrain(pGrip + 1, 10, 90); gripper.write(pGrip); break;
    case 'f': break; // Do nothing (stop)
  }
}