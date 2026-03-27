const String IR_PIC_SIZE =  "3242067719";
const String IR_AD_SUBT =   "3659859719";
const String IR_LEFT =      "2590312199";
const String IR_RIGHT =     "2640447239";
const String IR_UP =        "2673870599";
const String IR_DOWN =      "2657158919";
const String IR_RETURN =    "2540177159";

const int IR_DELAY = 200;

void handleIR() {
  if(checkIRSignal() == IR_PIC_SIZE) {
    delay(IR_DELAY);
    if(checkIRSignal() != IR_PIC_SIZE){
      return;
    }
    delay(IR_DELAY);
    if(checkIRSignal() != IR_PIC_SIZE){
      return;
    }
    delay(IR_DELAY);
    if(checkIRSignal() != IR_PIC_SIZE){
      return;
    }
    //went to active state
    turnStrip(LOW);
    turnDiode(LED_A_PIN, HIGH);
    delay(300);
    turnDiode(LED_M_PIN, HIGH);
    delay(300);
    turnDiode(LED_B_PIN, HIGH);
    delay(600);
    waitForNextIRSignal();
    String code = waitForNextSignalOtherThan(IR_PIC_SIZE);
    if(code == IR_UP) {
      blinkMarginalLeds();
      Serial.println("go UP");
      rollWindows(HIGH);
    } else if(code == IR_DOWN) {
      blinkMarginalLeds();
      Serial.println("go DOWN");
      rollWindows(LOW);
    } else if(code == IR_AD_SUBT) {
      Serial.println("go DEBUG mode");
      handleIRDebugMode();
    } else {
      Serial.println(code);
      Serial.println("other code:");
      Serial.println(code);
      turnStrip(LOW);
      return;
    }
  }
}

void handleIRDebugMode() {
  turnDiodes(0, 1, 0);
  int selectedWindow = 0;
  while(true) {
    String code = waitForNextIRSignal();
    if(code == IR_LEFT) {
      selectedWindow = -1;
      turnDiodes(1, 0, 0);
    } else if(code == IR_RIGHT) {
      selectedWindow = 1;
      turnDiodes(0, 0, 1);
    } else if(code == IR_UP || code == IR_DOWN) {
      bool direction = code == IR_UP;
      int amount = IR_DELAY;
      if(selectedWindow == -1) {
        rollWindow(motorA, direction, amount);
      } else if(selectedWindow == 1) {
        rollWindow(motorB, direction, amount);
      }
    } else if(code == IR_RETURN) {
      delay(IR_DELAY);
      if(checkIRSignal() == IR_RETURN){
        delay(IR_DELAY);
        if(checkIRSignal() == IR_RETURN){
          turnDiodes(1, 0, 1);
          while(true) {
            code = waitForNextIRSignal();
            if(code == IR_UP) {
              blinkMarginalLeds();
              windowsState = STATE_ROLLED_UP;
              return;
            } else if(code == IR_DOWN) {
              blinkMarginalLeds();
              windowsState = STATE_ROLLED_DOWN;
              return;
            }
          }
        }
      }
    }
  }
}

String waitForNextIRSignal() {
  while(true){
    if (IrReceiver.decode()) {
      String code = String(IrReceiver.decodedIRData.decodedRawData);
      IrReceiver.resume();
      return code;
    }
  }
}

String waitForNextSignalOtherThan(String omitCode) {
  while(true){
    String code = waitForNextIRSignal();
    if(code != omitCode && code != "") {
      return code;
    }
  }
}

String checkIRSignal() {
    if (IrReceiver.decode()) {
      String code = String(IrReceiver.decodedIRData.decodedRawData);
      IrReceiver.resume();
      Serial.println(code);
      Serial.println("code");
      return code;
    }
    return "";
}