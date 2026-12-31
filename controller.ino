const int pinX = A0;
const int pinY = A1;
const int pinSW = 2;

const int pinLED = 8;
const int pinBuzzer = 9;

// Center deadzone where LED and buzzer stay off
const int DEADZONE_LOW = 460;
const int DEADZONE_HIGH = 564;

void setup() {
  Serial.begin(115200);
  pinMode(pinSW, INPUT_PULLUP);
  pinMode(pinLED, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
}

void loop() {
  int xVal = analogRead(pinX);
  int yVal = analogRead(pinY);
  int btnState = !digitalRead(pinSW);

  // True whenever joystick is pushed outside the middle deadzone
  bool isMoved = (xVal < DEADZONE_LOW || xVal > DEADZONE_HIGH ||
                  yVal < DEADZONE_LOW || yVal > DEADZONE_HIGH);

  if (isMoved) {
    digitalWrite(pinLED, HIGH);
    tone(pinBuzzer, 1200); // Stays on while held in any direction
  } else {
    digitalWrite(pinLED, LOW);
    noTone(pinBuzzer);     // Turns off in the middle
  }

  Serial.print(xVal);
  Serial.print(",");
  Serial.print(yVal);
  Serial.print(",");
  Serial.println(btnState);

  delay(15);
}
