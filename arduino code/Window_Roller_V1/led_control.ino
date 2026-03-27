const unsigned long blinkInterval = 500; // Interval for 2 Hz blinking (500 ms on/off)
bool blinkState = LOW;
unsigned long previousMillis = 0;

void prepareLedPins() {
  for (int i=0; i< 3; i++) {
      pinMode(LED_PINS[i], OUTPUT);
  }
}

void handleLedControl() {
  if(windowsState == STATE_UNREADY) {
    flashLedsRed();
  } else {
    turnStrip(LOW);
  } 
}

void flashLedsRed() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= blinkInterval) {
    previousMillis = currentMillis; // Save the current time
    blinkState = !blinkState;
    if(blinkState){
      turnStrip(HIGH);
    } else {
      turnStrip(LOW);
    }
  }
}

void turnStrip(bool state) {
  for (int i = 0; i <= 3; i++) {
    digitalWrite(LED_PINS[i], state);
  }
}

void turnDiode(int diodePin, bool state) {
  digitalWrite(diodePin, state);
}

void turnDiodes(bool state1, bool state2, bool state3) {
  digitalWrite(LED_PINS[0], state1);
  digitalWrite(LED_PINS[1], state2);
  digitalWrite(LED_PINS[2], state3);
}

void blinkMarginalLeds() {
  turnStrip(LOW);
  delay(300);
  turnDiodes(1, 0, 1);
  delay(300);
  turnStrip(LOW);
  delay(300);
  turnDiodes(1, 0, 1);
  delay(300);
  turnStrip(LOW);
}