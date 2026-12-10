// This code is for a Bluetooth, remote-controlled robot
// Each joystick controls one of the motors
// Parts used: 
//    2x TT motors
//    2x Joysticks for controller
//    2x Bluetooth module
//    2x Arduino Uno R3

#include <SoftwareSerial.h>
#include <Adafruit_MotorShield.h>
// Arduino RX (Pin 2) connects to JDY-16 TX
// Arduino TX (Pin 3) connects to JDY-16 RX


constexpr uint8_t JDY16_TXD_PIN = 4;
constexpr uint8_t JDY16_RXD_PIN = 5; 

SoftwareSerial JDY16Serial(JDY16_TXD_PIN, JDY16_RXD_PIN); 

constexpr char START_BYTE = 0xAA;

struct JoystickInfo {
  uint16_t VRx : 10;
  uint16_t VRy : 10;
  bool SW : 1;
};

struct ControllerInfo {
  JoystickInfo leftJoystick;
  JoystickInfo rightJoystick;
};

Adafruit_MotorShield AFMS = Adafruit_MotorShield();

//Define motor pins M1 and M2 (there is also M3 and M4, check wiring)
Adafruit_DCMotor *myMotorL = AFMS.getMotor(3);
Adafruit_DCMotor *myMotorR = AFMS.getMotor(2);
int speed = 0;
void setup() {

  Serial.begin(9600);
  //Serial.println("Beginning Direct Communication between JDY-16 Bluetooth Module");

  JDY16Serial.begin(9600);
  AFMS.begin();
}

void loop() {
  ControllerInfo controllerInfo;
  if(!JDY16Serial.available()) {
    return;
  }

  JDY16Serial.readBytes((char*)(&controllerInfo), sizeof(ControllerInfo));
  
  // left and right joystick values 
  Serial.print("leftJoystick VRy: ");
  Serial.print(controllerInfo.leftJoystick.VRy);
  Serial.print(", rightJoystick VRy: ");
  Serial.println(controllerInfo.rightJoystick.VRy);

// left joystick
  if(controllerInfo.leftJoystick.VRy < 500) {
    // forward motor based on joystick angle input
    myMotorL->run(FORWARD);
    myMotorL->setSpeed(uint8_t((500 - controllerInfo.leftJoystick.VRy) / 500.0 * 255.0));
  }
  else if(controllerInfo.leftJoystick.VRy > 524) {
    // backward motor based on joystick angle input
    myMotorL->run(BACKWARD);
    myMotorL->setSpeed(uint8_t((controllerInfo.leftJoystick.VRy - 524) / 500.0 * 255.0));
  }
  else {
    // halts motor
    myMotorL->run(RELEASE);
  }

// right joystick
  if(controllerInfo.rightJoystick.VRy < 500) {
    // forward motor based on joystick angle input
    myMotorR->run(FORWARD);
    myMotorR->setSpeed(uint8_t((500 - controllerInfo.rightJoystick.VRy) / 500.0 * 255.0));
  }
  else if(controllerInfo.rightJoystick.VRy > 524) {
    // backward motor based on joystick angle input
    myMotorR->run(BACKWARD);
    myMotorR->setSpeed(uint8_t((controllerInfo.rightJoystick.VRy - 524) / 500.0 * 255.0));
  }
  else {
    // halts motor
    myMotorR->run(RELEASE);
  }

  /*
  if(JDY16Serial.available()) {
    Serial.write(JDY16Serial.read());
  }

  if(Serial.available()) {
    JDY16Serial.write(Serial.read());
  }
  */
}
