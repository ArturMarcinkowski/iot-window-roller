//commands:
const String MS_ROLL_DOWN = "roll-windows-down";
const String MS_ROLL_UP = "roll-windows-up";
const String MS_STATE_DOWN = "set-state-down";
const String MS_STATE_UP = "set-state-up";
const String MS_ROLL_WINDOW_1 = "roll-window-";
const String MS_A = "A-";
const String MS_B = "B-";
const String MS_AB = "AB-";
const String MS_UP = "up-";
const String MS_DOWN = "down-";

void handleSerial() {
  while (Serial.available() > 0) {
    // Read the incoming byte
    String receivedData = Serial.readString();
    receivedData.trim();
    if (receivedData == MS_ROLL_DOWN) {
      rollWindows(LOW);
    } else if (receivedData == MS_ROLL_UP) {
      rollWindows(HIGH);
    } else if(receivedData == MS_STATE_DOWN) {
      windowsState = STATE_ROLLED_DOWN;
      motorA.turnOffpwm();
      motorB.turnOffpwm();
    } else if(receivedData == MS_STATE_UP) {
      windowsState = STATE_ROLLED_UP;
      motorA.turnOffpwm();
      motorB.turnOffpwm();
      Serial.println("state set up");
    } else {
      customMessageControl(receivedData);
    }
  }
}

void customMessageControl(String message) {
  if(message.startsWith(MS_ROLL_WINDOW_1)) {
    message.remove(0, MS_ROLL_WINDOW_1.length());

    bool spinMotorA = false;
    bool spinMotorB = false;
    if(message.startsWith(MS_AB)) {
      spinMotorA = true;
      spinMotorB = true;
      message.remove(0, MS_AB.length());
    } else if(message.startsWith(MS_A)) {
      spinMotorA = true;
      message.remove(0, MS_A.length());
    } else if(message.startsWith(MS_B)) {
      spinMotorB = true;
      message.remove(0, MS_B.length());
    } else {
      Serial.println("Message not supported - wrong motor");
      return;
    }
    bool direction = false;
    if(message.startsWith(MS_UP)) {
      direction = HIGH;
      message.remove(0, MS_UP.length());
    } else if(message.startsWith(MS_DOWN)) {
      direction = LOW;
      message.remove(0, MS_DOWN.length());
    } else {      
      Serial.println("Message not supported - wrong direction");
      return;
    }
    int value = message.toInt();
    
    if(spinMotorA) {
      rollWindow(motorA, direction, value);
    }
    if(spinMotorB) {
      rollWindow(motorB, direction, value);
    }
  } else {
    Serial.println("Message not supported");
  }
}