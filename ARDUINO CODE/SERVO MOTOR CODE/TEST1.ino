// Delta Robot with Teensy 4.1
// Using AccelStepper or custom pulse generation

#include <AccelStepper.h>

// Motor definitions (Pulse/Dir)
AccelStepper motor1(AccelStepper::DRIVER, 2, 3);
AccelStepper motor2(AccelStepper::DRIVER, 4, 5);
AccelStepper motor3(AccelStepper::DRIVER, 6, 7);

// Delta parameters
#define GEAR_RATIO 10
#define STEPS_PER_REV 10000  // encoder resolution based
#define MAX_SPEED 50000       // pulses/sec
#define ACCELERATION 100000   // pulses/sec²

void setup() {
  motor1.setMaxSpeed(MAX_SPEED);
  motor1.setAcceleration(ACCELERATION);
  motor2.setMaxSpeed(MAX_SPEED);
  motor2.setAcceleration(ACCELERATION);
  motor3.setMaxSpeed(MAX_SPEED);
  motor3.setAcceleration(ACCELERATION);
}

// Delta Inverse Kinematics
void deltaIK(float x, float y, float z, 
             float &theta1, float &theta2, float &theta3) {
  // Delta IK math here
  // Returns angles for each arm
}

void moveTo(float x, float y, float z) {
  float t1, t2, t3;
  deltaIK(x, y, z, t1, t2, t3);
  
  // Convert angles to steps
  long s1 = t1 * STEPS_PER_REV * GEAR_RATIO / 360.0;
  long s2 = t2 * STEPS_PER_REV * GEAR_RATIO / 360.0;
  long s3 = t3 * STEPS_PER_REV * GEAR_RATIO / 360.0;
  
  motor1.moveTo(s1);
  motor2.moveTo(s2);
  motor3.moveTo(s3);
  
  // Run all motors simultaneously
  while(motor1.distanceToGo() != 0 || 
        motor2.distanceToGo() != 0 || 
        motor3.distanceToGo() != 0) {
    motor1.run();
    motor2.run();
    motor3.run();
  }
}

void loop() {
  // Pick and place cycle
  moveTo(0, 0, -200);      // Move to pick position
  delay(50);
  digitalWrite(20, HIGH);   // Suction ON
  delay(100);
  moveTo(0, 0, -150);      // Lift up
  moveTo(200, 0, -150);    // Move to place
  moveTo(200, 0, -200);    // Place down
  delay(50);
  digitalWrite(20, LOW);    // Suction OFF
  delay(50);
  moveTo(0, 0, -150);      // Return home
}
