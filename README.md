# Arduino Smart Home
## Project Concept


The Arduino Smart Home is a small cardboard house designed to demonstrate how sensors, actuators, and a dashboard work together. The project combines automatic functions with manual control.

A light sensor measures the surrounding light level, while a DHT11 sensor measures temperature and humidity. The user can control the lights, fan, parking barrier, and LCD through a Node-RED dashboard. The dashboard also displays sensor readings and temperature statistics.

The project is designed for a user who wants to monitor indoor conditions and control features of a small smart home. The dashboard helps the user understand changes in temperature, humidity, and light.

## Target Tier 

This project targets **Tier 2**. 

### Tier 2 Checklist

- [x] Two different sensors: LDR and DHT11.
- [x] Three input components: LDR, DHT11, and joystick button.
- [x] A component not used in class: joystick.
- [x] Two dashboard pages with different purposes.
- [x] Custom HTML and CSS in a dashboard template.
- [x] Temperature chart and live sensor indicators.
- [x] Moving average and minimum/maximum temperature with timestamps.
- [x] Reset button for temperature statistics.
- [x] Temperature alert configured and tested in Node-RED with a simulated high reading.
- [x] Raw light value displayed beside a converted percentage.
- [ ] Verify adjustable light thresholds with the connected Arduino.
- [ ] Test malformed serial messages and confirm they are ignored.
- [ ] Verify all dashboard controls and the physical setup.
- [x] Arduino sends sensor readings to Node-RED through the serial port.
- [ ] Verify that the LEDs respond to the light sensor in automatic mode.
- [x] Tested manual lighting controls from the dashboard.
- [ ] Verify at least one additional dashboard control with the connected Arduino.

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

The light thresholds use the raw ADC reading, which ranges from 0 to 1023. The sketch starts with a dark threshold of 5 and a bright threshold of 20. These values can be adjusted through the dashboard and may need calibration based on the actual light sensor readings.

### Manual Lighting

The lights can be controlled from the Node-RED dashboard. The user can select the red LED, blue LED, both LEDs, or turn both off. The Automatic button returns control to the light sensor. 


## Parking Barrier

A servo motor controls the parking barrier. The user can open and close the barrier using the Node-RED dashboard.

The joystick button can also toggle the barrier between open and closed positions. In the current sketch, the servo moves to 90 degrees when the barrier opens and to 0 degrees when it closes.



## Arduino and Node-RED Communication

Arduino and Node-RED communicate in both directions through the serial port at 9600 baud.

Arduino sends sensor readings and status messages to Node-RED. The dashboard sends commands to control the lights, fan, parking barrier, LCD, and light thresholds.

The Arduino processes each command after receiving a newline character.

### Serial Message Format and Validation

Arduino sends sensor readings to Node-RED as text messages. Examples:

- `Light: 4 | Mode: AUTO`
- `Temperature: 21.10 C | Humidity: 48.00 %`

Node-RED uses regular expressions to check the format of the light, temperature, and humidity messages before displaying their values. Messages that do not match the expected format are ignored. The humidity value is also checked to ensure it is between 0 and 100.

Commands sent from Node-RED include `AUTO`, `RED`, `FAN_ON`, `GATE_OPEN`, `LCD:message`, `DARK:number`, and `BRIGHT:number`. Each command is followed by a newline so Arduino can process it.

Testing malformed messages is still pending.

## Node-RED Dashboard

The dashboard has two pages:

### Smart Home

This page includes controls for the lights, fan, parking barrier, automatic light thresholds, and LCD message.

### Sensors & Statistics

This page displays temperature, humidity, and light sensor readings. It also includes a temperature history chart, a temperature alert, and live statistics.

The statistics calculate the average of the latest 10 temperature readings and the minimum and maximum readings with their timestamps. A reset button clears the temperature statistics.
The temperature chart and statistics have displayed sensor readings on the dashboard. The reset button was tested and restarted the statistics.

The high-temperature alert was tested in Node-RED using a simulated reading of 31 °C. The light conversion was checked using a raw reading of 3, which displayed as 0.3% after rounding.

The adjustable light thresholds and the alert's appearance on the dashboard still need further testing.


### Light Sensor Conversion

The light sensor sends a raw analog reading from 0 to 1023. Node-RED converts this value to a percentage using:

Percentage = (raw value / 1023) × 100

For example, a raw reading of 3 is approximately 0.3% after rounding. This percentage represents the Arduino's ADC range; it is not a measurement of light in lux.

### Why the Temperature Statistics Are Useful

The moving average helps the user see the recent temperature without focusing on only one reading. The minimum and maximum values show the temperature extremes since the last reset, and their timestamps show when they occurred.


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

### Node-RED Packages

The project uses the following Node-RED packages:

- `@flowfuse/node-red-dashboard` — version 1.30.2
- `node-red-node-serialport` — version 2.0.3

Node-RED version: 4.1.1

## Wiring and Physical Setup

The Arduino and breadboard are placed on the roof of the cardboard house. The temperature and humidity sensor is positioned inside the house. A wiring diagram and photographs of the real project will be added as development progresses. 

## Repository 
- `arduino code/`— Arduino sketch.
- `node-red/flows.json`— the current Node-RED flow.
-  `README.md` — project documentation.
 
 ## Next Steps

1. Verify the adjustable light thresholds with the connected Arduino.
2. Test malformed sensor messages and confirm they are ignored.
3. Verify the parking barrier, joystick, fan, and LCD controls.
4. Complete the wiring diagram and add at least two photos of the physical setup.
5. Export the latest Node-RED flow and update it in the repository.
6. Continue testing and prepare the project demonstration.
   

## Process and Reflection

I started by connecting LEDs and reading data from the light sensor and DHT11. I then connected Arduino to Node-RED and developed a dashboard to display readings and control the lights.

As the project developed, I added fan control, an LCD message, and a servo-controlled parking barrier. I also used the joystick button to control the barrier and created a second dashboard page for sensor readings and statistics.

One challenge was troubleshooting the original push button. This taught me to check both the wiring and the program logic when something does not work as expected.

The adjustable light thresholds still need further testing. I also need to complete the wiring diagram and verify the full physical setup.

In future improvements, I would make the wiring easier to follow and test each new feature before adding the next one.

## Tools and Technologies 
- Arduino IDE
-  Arduino Uno 
-   DHT sensor library by Adafruit 
-   Node-RED and Dashboard 2.0 
-    GitHub Desktop
- ChatGPT for learning, solving problems, and assistance with the dashboard and project write-up.
