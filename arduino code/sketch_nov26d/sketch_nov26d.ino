#include <DHT.h>

const int blueLed = 8;
const int redLed = 9;
const int lightSensor = A0;
const int dhtPin = 3;

DHT dht(dhtPin, DHT11);

const int darkThreshold = 5;
const int brightThreshold = 20;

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

  Serial.begin(9600);
  dht.begin();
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
}

      command = "";
    } else if (command.length() < 30) {
      command += incoming;
    } else {
      command = "";
    }
  }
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
    } else {
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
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