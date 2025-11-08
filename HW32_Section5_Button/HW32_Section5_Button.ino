const int buttonPin = 2;
const int ledPin = 3;

int state = 0;
int lastButtonState = HIGH;
bool buttonPressed = false;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

unsigned long previousBlinkTime = 0;
bool ledState = LOW;

void setup() {
  pinMode(buttonPin, INPUT);       // Button reads 0 when pressed
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  readButton();
  // LED behavior based on state
  switch (state) {
    case 0:
      digitalWrite(ledPin, HIGH); // Steady ON
      break;
    case 1:
      blinkLED(500); // Slow blink
      break;
    case 2:
      blinkLED(100); // Fast blink
      break;
  }
}

void readButton(){
  int btnstate = digitalRead(buttonPin);

  // Debounce logic
  if (btnstate != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (btnstate == LOW && !buttonPressed) {
      buttonPressed = true;
      state = (state + 1) % 3;
      Serial.print("State changed to: ");
      Serial.println(state);
    } else if (btnstate == HIGH) {
      buttonPressed = false;
    }
  }

  lastButtonState = btnstate;

}

void blinkLED(int interval) {
  unsigned long currentMillis = millis();
  if (currentMillis - previousBlinkTime >= interval) {
    previousBlinkTime = currentMillis;
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
}