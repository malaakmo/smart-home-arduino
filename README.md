# Arduino Smart Home
## Project Concept

The Arduino Smart Home is a small cardboard house designed to demonstrate how sensors, actuators and a dashboard can work together. The project combines automatic functions with manual control. A light sensor detects the surrounding light level, and a Node-RED dashboard allows the user to control the lights manually. A temperature and humidity sensor monitors conditions inside the house. A small fan, a servo-controlled door or window, and displays are planned as future additions.

## Target Tier 

This project targets **Tier 2**. 

The planned system includes multiple inputs, two-way communication with Node-RED, adjustable thresholds, live statistics and a dashboard with separate pages. Features will be documented as they are implemented and tested. 

## Preliminary Concept

The concept image shows an initial idea of the smart home. The design and placement of components may change during development. 
<img width="1536" height="1024" alt="Preliminary smart home concept" src="https://github.com/user-attachments/assets/f00a7d99-225c-4071-8b2d-dd7b9db939db" />

## Hardware Components

| Component | Purpose | Current Status | 
|------------|------------|------------| 
| Arduino Uno | Reads inputs and controls connected components | In use | 
| Light Sensor (LDR) | Measures the surrounding light level | Tested |
| Joystick Button | Planned for another manual control function | Tested previously; current use planned | 
| Blue LED | Represents a light inside the house | Tested | 
| Red LED | Represents a second light inside the house | Tested |
| DHT11 Temperature and Humidity Sensor | Measures indoor conditions | Tested | 
| Small DC Fan | Provides ventilation | Planned | 
| Servo Motor | Opens and closes a cardboard door or window | Planned |
| Display | Shows a welcome message and sensor readings | Planned | 
| Clock Display | Shows the time | Planned | 
| Breadboard, Resistors and Jumper Wires | Connect components together | In use |
| Node-RED Dashboard | Displays readings and controls lighting | In progress |

## Current Pin Configuration 

| Component | Arduino Connection |
|------------|------------| 
| Blue LED | Digital Pin 8 | 
| Red LED | Digital Pin 9 | 
| Light Sensor | Analog Pin A0 | 
| DHT11 Sensor Signal | Digital Pin 3 | 
| Joystick Button | Digital Pin 2; not used by the current sketch | 

Additional connections will be documented after testing.

## Current Functionality
### Fan Control

The fan is powered by an external power supply and can be
turned on and off using the Node-RED dashboard.

### LCD Display

The LCD1602 screen has been connected and tested with a
welcome message. The project sketch includes code to display
temperature and humidity; the combined setup still needs testing.

### Temperature and Humidity 

The DHT11 sensor measures temperature and humidity inside the house. The readings are displayed on the dashboard. 

### Automatic Lighting

The light sensor measures the surrounding light level. In automatic mode, the LEDs can turn on when it becomes dark and turn off when there is sufficient light. The current prototype uses fixed values for testing. These thresholds are planned to become adjustable through the dashboard.

### Manual Lighting

The lights can be controlled from the Node-RED dashboard. The user can select the red LED, blue LED, both LEDs or turn both off. The Automatic button returns control to the light sensor. 

## Temperature, Humidity and Ventilation

The DHT11 sensor monitors temperature and humidity inside the house. The fan is planned to operate manually or automatically. The final control logic will consider temperature and humidity and will be determined after testing. 

## Door or Window Control

A servo motor is planned to open and close a cardboard door or window. The final mechanism and control method will be documented after implementation. 

## Displays and Clock

A display is planned to show a welcome message and sensor readings. A separate clock display is also planned to show the time. 

## Arduino and Node-RED Communication

Arduino and Node-RED communicate through the serial port.
- Arduino sends sensor readings and the lighting mode. 
-  Node-RED sends lighting commands to Arduino.

 Additional commands and communication details will be
 documented as the project develops.

## Node-RED Dashboard 

The current dashboard displays:
- Light sensor readings. 
- Temperature and humidity readings. 
-  Buttons for manual lighting and automatic mode.

 Statistics, adjustable thresholds and additional dashboard
 pages are planned.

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
