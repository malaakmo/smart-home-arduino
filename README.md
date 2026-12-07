# Arduino Smart Home
## Project Concept


The Arduino Smart Home is a small cardboard house designed to demonstrate how sensors, actuators, and a dashboard work together. The project combines automatic functions with manual control.

A light sensor measures the surrounding light level, while a DHT11 sensor measures temperature and humidity. The user can control the lights, fan, parking barrier, and LCD through a Node-RED dashboard. The dashboard also displays sensor readings and temperature statistics.

## Target Tier 

This project targets **Tier 2**. 

The planned system includes multiple inputs, two-way communication with Node-RED, adjustable thresholds, live statistics and a dashboard with separate pages. Features will be documented as they are implemented and tested. 

## Preliminary Concept

The concept image shows an initial idea of the smart home. The design and placement of components may change during development. 
<img width="1536" height="1024" alt="Preliminary smart home concept" src="https://github.com/user-attachments/assets/f00a7d99-225c-4071-8b2d-dd7b9db939db" />



## Hardware Components

| Component | Purpose | Current Status |
| --- | --- | --- |
| Arduino Uno | Reads inputs and controls connected components | In use |
| Light Sensor (LDR) | Measures the surrounding light level | Tested |
| Joystick Button | Toggles the parking barrier | Added to the sketch; needs verification |
| Blue LED | Represents a light inside the house | Tested |
| Red LED | Represents a second light inside the house | Tested |
| DHT11 Sensor | Measures temperature and humidity | Tested |
| Small DC Fan | Provides ventilation | Connected and tested |
| Servo Motor | Opens and closes the parking barrier | Added; needs verification |
| LCD1602 | Displays a message and sensor readings | Connected; combined display needs verification |
| Breadboard, Resistors and Jumper Wires | Connect components together | In use |
| Node-RED Dashboard | Displays readings and controls the house | In progress |

## Current Pin Configuration

| Component | Arduino Connection |
| --- | --- |
| Blue LED | Digital pin 8 |
| Red LED | Digital pin 9 |
| Light sensor | Analog pin A0 |
| DHT11 sensor signal | Digital pin 3 |
| Joystick button | Digital pin 2, using INPUT_PULLUP |
| Fan control | Digital pin 6 |
| Parking servo signal | Digital pin 13 |
| LCD1602 | Pins 4, 5, 7, 10, 11, and 12 |

These are the pin assignments in the current Arduino sketch. The complete wiring diagram will be added after checking the physical setup.



Additional connections will be documented after testing.


## Current Functionality

### Fan Control

The fan is powered by an external power supply and can be turned on and off manually using the Node-RED dashboard. In the current sketch, the fan does not operate automatically based on temperature or humidity.

### LCD Display

The LCD1602 is programmed to display a message and show temperature and humidity readings. The user can send a message from the Node-RED dashboard.

The combined LCD and sensor display still needs to be verified.

### Temperature and Humidity

The DHT11 sensor measures temperature and humidity. The readings are displayed on the Node-RED dashboard.

### Automatic Lighting

The light sensor measures the surrounding light level. In automatic mode, both LEDs turn on when the sensor reading is at or below the dark threshold. They turn off when the reading is at or above the bright threshold.

The dashboard includes controls for adjusting both thresholds. The dark threshold must be lower than the bright threshold. The threshold controls still need to be tested with the connected Arduino.

### Manual Lighting

The lights can be controlled from the Node-RED dashboard. The user can select the red LED, blue LED, both LEDs, or turn both off. The Automatic button returns control to the light sensor. 


## Parking Barrier

A servo motor controls the parking barrier. The user can open and close the barrier using the Node-RED dashboard.

The joystick button can also toggle the barrier between open and closed positions. In the current sketch, the servo moves to 90 degrees when the barrier opens and to 0 degrees when it closes.



## Arduino and Node-RED Communication

Arduino and Node-RED communicate in both directions through the serial port at 9600 baud.

Arduino sends sensor readings and status messages to Node-RED. The dashboard sends commands to control the lights, fan, parking barrier, LCD, and light thresholds.

The Arduino processes each command after receiving a newline character.

## Node-RED Dashboard

The dashboard has two pages:

### Smart Home

This page includes controls for the lights, fan, parking barrier, automatic light thresholds, and LCD message.

### Sensors & Statistics

This page displays temperature, humidity, and light sensor readings. It also includes a temperature history chart, a temperature alert, and live statistics.

The statistics calculate the average of the latest 10 temperature readings and the minimum and maximum readings with their timestamps. A reset button clears the temperature statistics.

The chart, statistics, alert, and light conversion still need to be tested with real sensor readings.
## How to Run the Project

### Arduino

1. Open the Arduino sketch in Arduino IDE.
2. Install the DHT sensor library by Adafruit and any required dependencies.
3. Connect the Arduino Uno to the computer using USB.
4. Select the correct board and COM port in Arduino IDE.
5. Upload the sketch to the Arduino.

### Node-RED

1. Start Node-RED and open it in a web browser.
2. Install Dashboard 2.0 and the serial port nodes used by the project.
3. Import the `node-red/flows.json` file.
4. Configure the serial connection to use the Arduino's COM port and 9600 baud.
5. Close the Arduino Serial Monitor if it is using the same port.
6. Click Deploy.
7. Open the dashboard and select the Smart Home or Sensors & Statistics page.

The COM port may be different on another computer.

## Wiring and Physical Setup

The Arduino and breadboard are placed on the roof of the cardboard house. The temperature and humidity sensor is positioned inside the house. A wiring diagram and photographs of the real project will be added as development progresses. 

## Repository 
- `arduino code/`— Arduino sketch.
- `node-red/flows.json`— the current Node-RED flow.
-  `README.md` — project documentation.
 
 -   ## Next Steps
   
 1. Make light thresholds adjustable from the dashboard. (done )
 2. Connect and test the fan. (done ) 
 3.  Build and test a servo-controlled door or window.
 4. Add displays for information and time.
 5. Add dashboard statistics and a reset control.
 6. Develop additional dashboard pages and controls.
 7. Add a wiring diagram and project photos.
 8. Continue testing and documentation.
   

## Process and Reflection 

So far, I have learned how to connect LEDs, read a light sensor and a DHT11 sensor, and send readings to Node-RED. I have also tested lighting control from the dashboard. One challenge was troubleshooting the original push button. Testing both the hardware and software helped me understand the importance of checking wiring and program logic. The joystick button was used for lighting during an earlier test; its use for another function is planned.

## Tools and Technologies 
- Arduino IDE
-  Arduino Uno 
-   DHT sensor library by Adafruit 
-   Node-RED and Dashboard 2.0 
-    GitHub Desktop
