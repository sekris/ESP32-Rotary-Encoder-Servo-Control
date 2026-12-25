
#include <ESP32Servo.h>

Servo servo;

// GPIO configuration
const int servoPin = 18;

const int encoderCLK = 32;
const int encoderDT  = 33;
const int encoderSW  = 25;

// Servo configuration
int servoAngle = 90;
const int minAngle = 0;
const int maxAngle = 180;
const int angleStep = 5;

// Encoder state
int lastEncoderState;
int encoderPosition = 0;

const int8_t encoderTable[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

// Button debounce
bool lastButtonReading = HIGH;
bool buttonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 30;

void setup() {
  Serial.begin(115200);

  pinMode(encoderCLK, INPUT_PULLUP);
  pinMode(encoderDT, INPUT_PULLUP);
  pinMode(encoderSW, INPUT_PULLUP);

  lastEncoderState =
    (digitalRead(encoderCLK) << 1) |
     digitalRead(encoderDT);

  servo.setPeriodHertz(50);
  servo.attach(servoPin, 500, 2400);
  servo.write(servoAngle);

  Serial.println("Servo encoder control ready");
}

void loop() {

  // Read encoder
  int currentState =
    (digitalRead(encoderCLK) << 1) |
     digitalRead(encoderDT);

  int index = (lastEncoderState << 2) | currentState;

  encoderPosition += encoderTable[index];
  lastEncoderState = currentState;

  // One encoder detent = usually 4 transitions
  if (encoderPosition >= 4) {
    encoderAngle(1);
    encoderPosition = 0;
  }
  else if (encoderPosition <= -4) {
    encoderAngle(-1);
    encoderPosition = 0;
  }

  // Read encoder push button
  bool reading = digitalRead(encoderSW);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        servoAngle = 90;
        servo.write(servoAngle);
        Serial.println("Reset: 90 degrees");
      }
    }
  }

  lastButtonReading = reading;
}

void encoderAngle(int direction) {

  servoAngle += direction * angleStep;
  servoAngle = constrain(servoAngle, minAngle, maxAngle);

  servo.write(servoAngle);

  Serial.print("Servo angle: ");
  Serial.println(servoAngle);
}
