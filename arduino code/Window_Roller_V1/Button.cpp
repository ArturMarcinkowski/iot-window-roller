#include "Button.h"

Button::Button(int p) {
    pin = p;

    pinMode(pin, INPUT);
    lastState = digitalRead(pin);
    counter = 0;
}

// Turn motor on
void Button::checkState() {
    bool currentState = digitalRead(pin);
    if(currentState != lastState) {
        counter++;
        lastState = currentState;
    }
}

int Button::getCounter() {
    return counter;
}

bool Button::getState() {
    return digitalRead(pin);
}

int Button::getPin() {
  return pin;
}

void Button::resetCounter() {
  counter = 0;
}