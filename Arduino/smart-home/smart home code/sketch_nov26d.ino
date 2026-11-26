// led & light sensor


const int blueLed = 8;
const int redLed = 9;
const int joystickButton = 2;
const int lightSensor = A0;

const int darkThreshold = 5;
const int brightThreshold = 20;

bool automaticMode = true;
bool autoLightsOn = false;
int lightMode = 0;

int lastReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastChangeTime = 0;
const unsigned long debounceTime = 50;

unsigned long lastLightRead = 0;
const unsigned long lightReadInterval = 500;

void setup() {
  pinMode(blueLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(joystickButton, INPUT_PULLUP);

  Serial.begin(9600);
  updateLights();
}

void loop() {
  checkJoystick();
  readLightSensor();
}

void checkJoystick() {
  int reading = digitalRead(joystickButton);

  if (reading != lastReading) {
    lastChangeTime = millis();
  }

  if (millis() - lastChangeTime >= debounceTime) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      if (stableButtonState == LOW) {
        if (automaticMode) {
          automaticMode = false;
          lightMode = 1;
        } else {
          lightMode = (lightMode + 1) % 4;
        }
        updateLights();
      }
    }
  }

  lastReading = reading;
}

void readLightSensor() {
  if (millis() - lastLightRead >= lightReadInterval) {
    lastLightRead = millis();
    int lightValue = analogRead(lightSensor);

    Serial.print("Light: ");
    Serial.print(lightValue);
    Serial.print(" | Mode: ");
    Serial.println(automaticMode ? "AUTO" : "MANUAL");

    if (automaticMode) {
      if (lightValue <= darkThreshold) {
        autoLightsOn = true;
      } else if (lightValue >= brightThreshold) {
        autoLightsOn = false;
      }
      updateLights();
    }
  }
}

void updateLights() {
  if (automaticMode) {
    digitalWrite(blueLed, autoLightsOn ? HIGH : LOW);
    digitalWrite(redLed, autoLightsOn ? HIGH : LOW);
  } else {
    digitalWrite(blueLed, lightMode == 1 || lightMode == 3);
    digitalWrite(redLed, lightMode == 2 || lightMode == 3);
  }
}