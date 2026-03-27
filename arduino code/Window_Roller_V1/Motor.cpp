#include "Motor.h"
#include "button.h"

Motor::Motor(int p1, int p2, int pwm, int pwmVal, int button) {
    pin1 = p1;
    pin2 = p2;
    pinPWM = pwm;
    pwmValue = pwmVal;
    state = 0;
    buttonPin = button;

    pinMode(pin1, OUTPUT);
    pinMode(pin2, OUTPUT);
    pinMode(pinPWM, OUTPUT);
    turnOff();
}

// Turn motor on
void Motor::turnDown() {
    state = -1;
    analogWrite(pinPWM, pwmValue / 2);
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, HIGH);
}

void Motor::turnUp() {
    state = 1;
    analogWrite(pinPWM, pwmValue);
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, LOW);
}

// Turn motor off
void Motor::turnOff() {
    state = 0;
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, HIGH);
    analogWrite(pinPWM, 255);
}

void Motor::turnOffpwm() {
  analogWrite(pinPWM, 0);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, LOW);
}

void Motor::turn(bool direction) {
    if(direction) {
      turnUp();
    } else {
      turnDown();
    }
}

int Motor::getButtonPin() {
  return buttonPin;
}

// Get motor state
int Motor::getState() {
    return state;
}

void Motor::reducePWM() {
  analogWrite(pinPWM, pwmValue / 3);
}