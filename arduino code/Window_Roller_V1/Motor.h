#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>
#include "button.h"

class Motor {
private:
    int pin1;
    int pin2;
    int pinPWM;
    int pwmValue;
    int state;
    int buttonPin;

public:
    // Constructor
    Motor(int p1, int p2, int pwm, int pwmVal, int button);

    void turnUp();
    void turnDown();
    void turn(bool direction);
    void turnOff();
    void turnOffpwm();
    int getState();    
    int getButtonPin();
    void reducePWM();
};

#endif // MOTOR_H