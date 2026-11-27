# Arduino Smart Home

## Project Concept

The Arduino Smart Home is a small cardboard house designed
to demonstrate how sensors, actuators and a dashboard can
work together.

The project combines automatic functions with manual
control. A light sensor detects the surrounding light
level, while a joystick button allows the user to change
the lighting manually.

The planned system will also monitor temperature and
humidity, control a small fan and open or close a cardboard
door or window using a servo motor. Displays and a Node-RED
dashboard are planned to show information and provide
additional controls.

## Target Tier

This project targets **Tier 2**.

The planned system will include multiple inputs, two-way
communication with Node-RED, adjustable thresholds, live
statistics and a dashboard with separate pages. These
features will be documented as they are implemented.

## Preliminary Concept

The concept image shows an initial idea of the smart home.
The design and placement of components may change during
development.
<img width="1536" height="1024" alt="image" src="https://github.com/user-attachments/assets/f00a7d99-225c-4071-8b2d-dd7b9db939db" />



## Hardware Components

| Component | Purpose | Current Status |
|------------|------------|------------|
| Arduino Uno | Reads inputs and controls connected components | In use |
| Light Sensor (LDR) | Measures the surrounding light level | Tested |
| Joystick Button | Provides manual control of the lights | Tested |
| Blue LED | Represents a light inside the house | Tested |
| Red LED | Represents a second light inside the house | Tested |
| Temperature and Humidity Sensor | Measures indoor conditions | Planned |
| Small DC Fan | Provides ventilation | Planned |
| Servo Motor | Opens and closes a cardboard door or window | Planned |
| Display | Shows a welcome message and sensor readings | Planned |
| Clock Display | Shows the time | Planned |
| Breadboard, Resistors and Jumper Wires | Connect components together | In use |
| Node-RED Dashboard | Monitoring and control interface | Planned |

## Current Pin Configuration

| Component | Arduino Connection |
|------------|------------|
| Blue LED | Digital Pin 8 |
| Red LED | Digital Pin 9 |
| Joystick Button | Digital Pin 2 |
| Light Sensor | Analog Pin A0 |

The table above describes the current prototype.
Additional connections will be documented after testing.

## Current Functionality

### Automatic Lighting

The light sensor measures the surrounding light level.
In automatic mode, the LEDs can turn on when it becomes
dark and turn off when there is sufficient light.

The current prototype uses fixed values for testing.
These thresholds are planned to become adjustable through
the dashboard.

### Manual Lighting

The joystick button allows the user to switch to manual
mode and cycle through different lighting combinations.

Restarting the Arduino returns the prototype to automatic
mode.

## Temperature, Humidity and Ventilation

A temperature and humidity sensor is planned to monitor
conditions inside the house.

The fan is planned to operate manually or automatically.
The final control logic will be determined after testing.

## Door or Window Control

A servo motor is planned to open and close a cardboard
door or window.

The final mechanism and control method will be documented
after implementation.

## Displays and Clock

A display is planned to show a welcome message and sensor
readings.

A separate clock display is also planned to show the time.

## Arduino and Node-RED Communication

The planned system will use serial communication between
Arduino and Node-RED.

- Arduino will send sensor readings and device status.
- Node-RED will send control commands to Arduino.

The communication structure will be documented after
implementation.

## Planned Dashboard

The Node-RED dashboard is expected to provide:

- Live sensor monitoring
- Device status information
- Basic statistics
- Remote controls for selected functions
- Adjustable thresholds

Additional features will be documented after implementation
and testing.

## Wiring and Physical Setup

The Arduino and breadboard are currently placed on the roof
of the cardboard house.

A wiring diagram and photographs of the real project will
be added as development progresses.

## Repository

- `System/` — Arduino source code and project files.
- `docs/` — Images and documentation files.
- `README.md` — Project documentation.

## Next Steps

1. Connect and test the temperature and humidity sensor.
2. Connect and test the fan.
3. Build and test a servo-controlled door or window.
4. Add displays for information and time.
5. Develop communication with Node-RED.
6. Create the dashboard.
7. Add a wiring diagram and project photos.
8. Continue testing and documentation.

## Process and Reflection

So far, I have learned how to connect LEDs, read a light
sensor and use a joystick button for manual control.

One challenge was troubleshooting the original push button.
Testing both the hardware and software helped me understand
the importance of checking wiring and program logic.

Further lessons, challenges and solutions will be documented
throughout the development process.

## Tools and Technologies

- Arduino IDE
- Arduino Uno
- GitHub Desktop
- Node-RED (planned)
