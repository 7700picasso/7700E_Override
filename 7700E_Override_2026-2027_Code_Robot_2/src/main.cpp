/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       7700E                                                     */
/*    Created:      12/28/2026, 3:52:44 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

using namespace vex;

// A global instance of competition
competition Competition;
brain Brain;
controller Controller;

// Motors 
motor RF = motor(PORT1, ratio6_1, true);
motor RB = motor(PORT5, ratio6_1, true);
motor LF = motor(PORT11, ratio6_1, true);
motor LB = motor(PORT15, ratio6_1, true);

//Claw
motor rclaw = motor(PORT8, ratio18_1, false);
digital_out rclawP = digital_out(Brain.ThreeWirePort.A);

//Lift
motor DR6B1 = motor(PORT19, ratio6_1, true);
motor DR6B2 = motor(PORT20, ratio6_1, false);

//Toggle
motor sideToggle = motor(PORT13, ratio6_1, false);

// define your global instances of motors and other devices here

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

// drive functions

void driveBrake(){
  RF.stop(brake);
  RB.stop(brake);
  LF.stop(brake);
  LB.stop(brake);
}

void drive(int lspeed, int rspeed, int wt){
  RF.spin(forward, rspeed, pct);
  RB.spin(forward, rspeed, pct);
  LF.spin(forward, lspeed, pct);
  LB.spin(forward, lspeed, pct);

  wait(wt, msec);
}

// Claw functions

void clamp(){
  rclawP.set(!rclawP.value());
}

void clawSpin(){
  rclaw.spin(forward, 100, pct);
}

// Lift functions

void liftUP(){
  DR6B1.spin(forward, -60, pct);
  DR6B2.spin(forward, -60, pct);
}

void liftDOWN(){
	while(DR6B1.current(amp) < 1){
		DR6B1.spin(forward, 60, pct);
		DR6B2.spin(forward, 60, pct);
	}
	DR6B1.stop(brake);
	DR6B2.stop(brake);
	printf("liftstop\n");
}

void downLift(){
  DR6B1.spin(forward, 60, pct);
  DR6B2.spin(forward, 60, pct);
}

// Toggle functions

void toggle(){
  sideToggle.spin(forward, 100, pct);
}

void toggleAuton(int wt){
  sideToggle.spin(forward, 100, pct);
  wait(wt, msec);
}


void pre_auton(void) {

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
  // ..........................................................................
  // Insert autonomous user code here.
  // ..........................................................................
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void usercontrol(void) {
  // User control code here, inside the loop

  Controller.ButtonA.pressed(clamp);

  while (1) {
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.

    if (Controller.ButtonR2.pressing()){
		downLift();
	}else if (Controller.ButtonR1.pressing()){
		liftUP();
	}else{
		DR6B1.stop(brake);
		DR6B2.stop(brake);
	}

    if (Controller.ButtonL2.pressing()){
        clawSpin();
    }else{
        rclaw.stop(brake);
    }

    if (Controller.ButtonL1.pressing()){
      toggle();
    }else{
      sideToggle.stop(brake);
    }

    
    // ........................................................................
    // Insert user code here. This is where you use the joystick values to
    // update your motors, etc.
    // ........................................................................

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
