#include <DHT.h>
#include <LiquidCrystal.h>
#include <Servo.h>

// Arduino pin assignments for the connected hardware.
const int blueLed = 8;
const int redLed = 9;
const int fanPin = 6;
const int lightSensor = A0;
const int dhtPin = 3;

const int servoPin = 13;
const int joystickButton = 2;

DHT dht(dhtPin, DHT11);
LiquidCrystal lcd(4, 5, 7, 10, 11, 12);
Servo parkingServo;

// Starting light thresholds; the dashboard can change both values.
int darkThreshold = 5;
int brightThreshold = 20;

bool automaticMode = true;
bool autoLightsOn = false;
int lightMode = 0;

String lcdMessage = "";

// Parking barrier
const int gateClosedAngle = 0;
const int gateOpenAngle = 90;
bool gateOpen = false;

// Joystick button debounce
bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastButtonChange = 0;
const unsigned long debounceDelay = 50;

// Sensor reading intervals
unsigned long lastLightRead = 0;
const unsigned long lightReadInterval = 500;

unsigned long lastDhtRead = 0;
const unsigned long dhtReadInterval = 2000;

// Configure the hardware and start serial communication.
void setup() {
  pinMode(blueLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(fanPin, OUTPUT);
  pinMode(joystickButton, INPUT_PULLUP);

  digitalWrite(fanPin, LOW);

  Serial.begin(9600);
  dht.begin();

  lcd.begin(16, 2);
  lcd.clear();

  parkingServo.attach(servoPin);
  parkingServo.write(gateClosedAngle);

  updateLights();
}

// Run each task repeatedly without a long blocking delay.
void loop() {
  checkDashboard();
  checkJoystick();
  readLightSensor();
  readTemperatureHumidity();
}

// Read newline-terminated serial commands and control the hardware.
void checkDashboard() {
  static String command = "";

  while (Serial.available() > 0) {
    char incoming = Serial.read();

    if (incoming == '\n') {
      command.trim();

      if (command == "AUTO") {
        automaticMode = true;
        updateLights();

      } else if (command == "MANUAL" || command == "OFF") {
        automaticMode = false;
        lightMode = 0;
        updateLights();

      } else if (command == "BLUE") {
        automaticMode = false;
        lightMode = 1;
        updateLights();

      } else if (command == "RED") {
        automaticMode = false;
        lightMode = 2;
        updateLights();

      } else if (command == "BOTH") {
        automaticMode = false;
        lightMode = 3;
        updateLights();

      } else if (command == "FAN_ON") {
        digitalWrite(fanPin, HIGH);

      } else if (command == "FAN_OFF") {
        digitalWrite(fanPin, LOW);

      } else if (command == "GATE_OPEN") {
        setGate(true);

      } else if (command == "GATE_CLOSE") {
        setGate(false);

      } else if (command.startsWith("LCD:")) {
        String newMessage = command.substring(4);

        if (isValidLcdMessage(newMessage)) {
          lcdMessage = newMessage;
          showLcdMessage();
          Serial.println("LCD message updated");
        } else {
          Serial.println("Invalid LCD message");
        }

      } else if (command.startsWith("DARK:")) {
        String valueText = command.substring(5);

        if (isValidNumber(valueText)) {
          int value = valueText.toInt();

          if (value >= 0 && value <= 1023 &&
              value < brightThreshold) {
            darkThreshold = value;

            Serial.print("Dark threshold set to: ");
            Serial.println(darkThreshold);
          } else {
            Serial.println("Invalid dark threshold");
          }
        } else {
          Serial.println("Invalid dark threshold");
        }

      } else if (command.startsWith("BRIGHT:")) {
        String valueText = command.substring(7);

        if (isValidNumber(valueText)) {
          int value = valueText.toInt();

          if (value >= 0 && value <= 1023 &&
              value > darkThreshold) {
            brightThreshold = value;

            Serial.print("Bright threshold set to: ");
            Serial.println(brightThreshold);
          } else {
            Serial.println("Invalid bright threshold");
          }
        } else {
          Serial.println("Invalid bright threshold");
        }
      }

      command = "";

    } else if (command.length() < 30) {
      command += incoming;

    } else {
      command = "";
    }
  }
}

// Debounce the joystick button and toggle the parking barrier on a press.
void checkJoystick() {
  bool reading = digitalRead(joystickButton);

  if (reading != lastButtonReading) {
    lastButtonChange = millis();
  }

  if (millis() - lastButtonChange >= debounceDelay) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      if (stableButtonState == LOW) {
        setGate(!gateOpen);
      }
    }
  }

  lastButtonReading = reading;
}

// Move the servo and report the barrier state over serial.
void setGate(bool open) {
  gateOpen = open;

  if (gateOpen) {
    parkingServo.write(gateOpenAngle);
    Serial.println("Gate: OPEN");
  } else {
    parkingServo.write(gateClosedAngle);
    Serial.println("Gate: CLOSED");
  }
}

// Limit LCD messages to 1–16 printable ASCII characters.
bool isValidLcdMessage(String value) {
  if (value.length() == 0 || value.length() > 16) {
    return false;
  }

  for (unsigned int i = 0; i < value.length(); i++) {
    if (value[i] < 32 || value[i] > 126) {
      return false;
    }
  }

  return true;
}

// Accept only a non-empty sequence of digits for threshold values.
bool isValidNumber(String value) {
  if (value.length() == 0 || value.length() > 4) {
    return false;
  }

  for (unsigned int i = 0; i < value.length(); i++) {
    if (value[i] < '0' || value[i] > '9') {
      return false;
    }
  }

  return true;
}

// Clear the first LCD row before displaying the new message.
void showLcdMessage() {
  lcd.setCursor(0, 0);
  lcd.print("                ");

  lcd.setCursor(0, 0);
  lcd.print(lcdMessage);
}

// Read light periodically and apply separate on/off thresholds in automatic mode.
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

// Read the DHT11 periodically, report valid readings, and update the LCD.
void readTemperatureHumidity() {
  if (millis() - lastDhtRead >= dhtReadInterval) {
    lastDhtRead = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Sensor reading failed");

      lcd.setCursor(0, 1);
      lcd.print("Sensor error    ");

    } else {
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      lcd.setCursor(0, 1);
      lcd.print("                ");

      lcd.setCursor(0, 1);
      lcd.print("T:");
      lcd.print(temperature, 1);
      lcd.print("C H:");
      lcd.print(humidity, 0);
      lcd.print("%");
    }
  }
}

// Apply the automatic light state or the selected manual light mode.
void updateLights() {
  if (automaticMode) {
    digitalWrite(blueLed, autoLightsOn ? HIGH : LOW);
    digitalWrite(redLed, autoLightsOn ? HIGH : LOW);
  } else {
    digitalWrite(blueLed, lightMode == 1 || lightMode == 3);
    digitalWrite(redLed, lightMode == 2 || lightMode == 3);
  }
}