#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <Dabble.h>
//Declare Libaries 
#include <helper_3dmath.h>
#include <MPU6050.h>
#include <MPU6050_6Axis_MotionApps20.h>

#include <I2Cdev.h>

#include <HCSR04.h>

#include <GUVA-S12SD.h>

#include <Adafruit_MotorShield.h>

#include <Vex.h>

#include <Adafruit_BusIO_Register.h>
#include <Adafruit_GenericDevice.h>
#include <Adafruit_I2CDevice.h>
#include <Adafruit_I2CRegister.h>
#include <Adafruit_SPIDevice.h>

#include <Wire.h>


Adafruit_MotorShield AFMS = Adafruit_MotorShield(); 

//Assign Motors to variables

Adafruit_DCMotor *motor1 = AFMS.getMotor(1);
Adafruit_DCMotor *motor2 = AFMS.getMotor(2);
Adafruit_DCMotor *motor3 = AFMS.getMotor(3);
Adafruit_DCMotor *motor4 = AFMS.getMotor(4);

const int TRIG = 8;
const int ECHOPIN[4] = {9,7,11,10};
int speed = 200; 
int ledPin = 4;   
boolean on = false;
boolean stopped = false; 
float duration;
boolean turning;



void stopAll() {
  motor1->run(RELEASE);
  motor2->run(RELEASE);
  motor3->run(RELEASE);
  motor4->run(RELEASE);
  turning = false;
}

void tempStop(){
  motor1->setSpeed(0);
  motor2->setSpeed(0);
  motor3->setSpeed(0);
  motor4->setSpeed(0);
  turning = false;
}
void forward(){
  motor1->setSpeed(speed);
  motor2->setSpeed(speed);
  motor3->setSpeed(speed);
  motor4->setSpeed(speed);
  motor1->run(BACKWARD);
  motor2->run(FORWARD);
  motor3->run(FORWARD);
  motor4->run(BACKWARD);
  turning = false;
}

void backward(){
  motor1->setSpeed(speed);
  motor2->setSpeed(speed);
  motor3->setSpeed(speed);
  motor4->setSpeed(speed);
  motor1->run(FORWARD);
  motor2->run(BACKWARD);
  motor3->run(BACKWARD);
  motor4->run(FORWARD);
  turning = false;
}

void turnLeft() {
  motor1->setSpeed(speed);
  motor2->setSpeed(speed);
  motor3->setSpeed(speed);
  motor4->setSpeed(speed);
  turning = true;

  // LEFT side backward``
  motor1->run(BACKWARD);
  motor4->run(BACKWARD);

  // RIGHT side forward
  motor2->run(BACKWARD); // motor2 forward = BACKWARD because of mounting
  motor3->run(BACKWARD); // same here
}

void turnRight(){
  motor1->setSpeed(speed);
  motor4->setSpeed(speed);
  motor2->setSpeed(speed);
  motor3->setSpeed(speed);
  
  motor1->run(FORWARD);
  motor2->run(FORWARD);
  motor3->run(FORWARD);
  motor4->run(FORWARD);
  turning = true;
}


long readUltrasonic(int echoPin) {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Read the echo
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  long distance = duration * 0.034 / 2;          // Convert to cm

  return duration;
}







void setup() {
  Serial.begin(9600);
  Dabble.begin(9600); 
  AFMS.begin(); 
  pinMode(ledPin, OUTPUT);
  motor1->setSpeed(0);
  motor2->setSpeed(0);
  motor3->setSpeed(0);
  motor4->setSpeed(0);

  pinMode(TRIG,OUTPUT);
for (int i = 0; i < 4; i++) {
    pinMode(ECHOPIN[i], INPUT);
}
  
  
}






void loop() {
  Dabble.processInput(); 

  long duration[4];

  duration[0] = readUltrasonic(ECHOPIN[0]);
  for (int i = 0; i < 4; i++) {
    duration[i] = readUltrasonic(ECHOPIN[i]);
    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(duration[i]);
    Serial.println(" cm");
    delay(70); 
    if((i == 1 || i == 3) && duration[i] < 1000 && duration[i] > 5){
      if(turning == true){
        tempStop();
      }
    }
    if((i== 2 || i == 0) && duration[i] < 900 && duration[i] > 5){
   tempStop();
    }
  }

 //If object is close to ultrasonic sensor stop
  //Controls 
  if (GamePad.isUpPressed())
  {
    Serial.print("UP");
    forward();
  }
   if (GamePad.isDownPressed())
  {
    Serial.print("DOWN");
    backward();
  }

  if (GamePad.isLeftPressed())
  {
    Serial.print("Left"); 
    turnLeft();
  }

  if (GamePad.isRightPressed())
  {
    Serial.print("Right");
    turnRight();
  }
  if (GamePad.isStartPressed())
  {
    Serial.print("Start");
    stopAll();
    
  }

  if (GamePad.isCirclePressed())
  {
    Serial.print("Circle");
    tempStop();
  }
    if (GamePad.isSquarePressed())
  {
    Serial.print("Square");
    digitalWrite(ledPin, HIGH);
    } 
    else {
      digitalWrite(ledPin, LOW);
  }
  }

   
