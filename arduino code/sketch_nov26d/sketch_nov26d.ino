#include <DHT.h>
#include <LiquidCrystal.h>

const int blueLed = 8;
const int redLed = 9;
const int fanPin = 6;
const int lightSensor = A0;
const int dhtPin = 3;

DHT dht(dhtPin, DHT11);
LiquidCrystal lcd(4, 5, 7, 10, 11, 12);

int darkThreshold = 5;
int brightThreshold = 20;

bool automaticMode = true;
bool autoLightsOn = false;
int lightMode = 0;

unsigned long lastLightRead = 0;
const unsigned long lightReadInterval = 500;

unsigned long lastDhtRead = 0;
const unsigned long dhtReadInterval = 2000;

void setup() {
  pinMode(blueLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(fanPin, OUTPUT);

  digitalWrite(fanPin, LOW);

  Serial.begin(9600);
  dht.begin();

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Hello Malaak!");
  lcd.setCursor(0, 1);
  lcd.print("Welcome home");

  updateLights();
}

void loop() {
  checkDashboard();
  readLightSensor();
  readTemperatureHumidity();
}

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

      } else if (command.startsWith("DARK:")) {
        String valueText = command.substring(5);

        if (isValidNumber(valueText)) {
          int value = valueText.toInt();

          if (value >= 0 && value <= 1023 && value < brightThreshold) {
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

          if (value >= 0 && value <= 1023 && value > darkThreshold) {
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

void readTemperatureHumidity() {
  if (millis() - lastDhtRead >= dhtReadInterval) {
    lastDhtRead = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Sensor reading failed");

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sensor error");

    } else {
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(temperature, 1);
      lcd.print(" C");

      lcd.setCursor(0, 1);
      lcd.print("Humidity: ");
      lcd.print(humidity, 0);
      lcd.print("%");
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