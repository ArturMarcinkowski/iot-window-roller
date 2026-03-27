#include <IRremote.h>
#include "Motor.h"
#include "button.h"

#define LED_A_PIN A5
#define LED_M_PIN A3
#define LED_B_PIN A4
#define IR_RECEIVER_PIN 3
#define WINDOW_SPIN_LENGHT_A 23
#define WINDOW_SPIN_LENGHT_B 24

const int LED_PINS[]    {LED_A_PIN, LED_M_PIN, LED_B_PIN};

const String STATE_UNREADY = "UNREADY";
const String STATE_READY = "READY";
const String STATE_ROLLED_DOWN = "ROLLED_DOWN";
const String STATE_ROLLED_UP = "ROLLED_UP";
String windowsState = STATE_UNREADY;

Button buttonA(A2);
Button buttonB(A0);
Motor motorA(7,8,6, 140, buttonA.getPin()); //IN4,IN3, PWM pin, PWM speed
Motor motorB(9,11,10, 140, buttonB.getPin()); //IN2, IN1, PWM pin, PWM speed

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVER_PIN, ENABLE_LED_FEEDBACK); // Start receiver
  prepareLedPins();
}

void loop() {
  handleSerial();
  handleIR();
  handleLedControl();
  buttonA.checkState();
  buttonB.checkState();
  delay(10);
}