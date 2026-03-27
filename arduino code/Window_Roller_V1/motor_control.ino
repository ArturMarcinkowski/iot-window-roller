void rollWindow(Motor motor, bool direction, int amount) {
  motor.turn(direction);
  delay(amount);
  motor.turnOff();
}

void rollWindows(bool direction) {
  if(!canWindowsRoll(direction)) {
    return;
  }
  if(direction) {
    windowsState = STATE_ROLLED_UP; 
  } else {
    windowsState = STATE_ROLLED_DOWN; 
  }
  Serial.println("Reseting counter:");
  Serial.println(buttonA.getCounter());
  buttonA.resetCounter();
  Serial.println(buttonA.getCounter());
  Serial.println("Reseted");
  buttonB.resetCounter();
  motorA.turn(direction);
  motorB.turn(direction);

  while(buttonA.getCounter() < WINDOW_SPIN_LENGHT_A || buttonB.getCounter() < WINDOW_SPIN_LENGHT_B) {
    buttonA.checkState();
    buttonB.checkState();
    if(buttonA.getCounter() >= WINDOW_SPIN_LENGHT_A) {
      motorA.turnOff();
    } else  if(buttonA.getCounter() * 2 >= WINDOW_SPIN_LENGHT_A && direction == LOW) {
      motorA.reducePWM();
    }
    if(buttonB.getCounter() >= WINDOW_SPIN_LENGHT_B) {
      motorB.turnOff();
    } else if(buttonB.getCounter() * 2 >= WINDOW_SPIN_LENGHT_B && direction == LOW) {
      motorB.reducePWM();
    }
    delay(2);
  }
  motorA.turnOff();
  motorB.turnOff();
  delay(500);
  motorA.turnOffpwm();
  motorB.turnOffpwm();
}

bool canWindowsRoll(bool direction) {
  if(windowsState == STATE_UNREADY) {
    return false;
  } else if(windowsState == STATE_ROLLED_DOWN && direction == LOW) {
    return false;
  } else if(windowsState == STATE_ROLLED_UP && direction == HIGH) {
    return false;
  }
  return true;
}