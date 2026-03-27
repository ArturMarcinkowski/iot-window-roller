#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

class Button {
private:
    int pin;
    bool lastState;
    int counter;

public:
    // Constructor
    Button(int p);

    void checkState();
    bool getState();
    int getCounter();
    void resetCounter();
    int getPin();
};

#endif // BUTTON_H