# esp8266-led-control-state-machine
ESP8266 LED control using serial commands and state-machine architecture
# ESP8266 LED Control using State Machine

This project implements a serial command–based LED control system on
the ESP8266 (NodeMCU) using a state-machine architecture.

The firmware is designed in a modular and non-blocking manner, similar
to real embedded systems used in industry.

## Features
- Serial command interface (UART)
- Supported commands: ON, OFF, BLINK
- Case-insensitive command parsing
- State-machine based system design
- Non-blocking LED blinking using millis()
- Safe command buffering with overflow handling

## Hardware
- ESP8266 NodeMCU
- Built-in LED (active LOW)

## How to Run
1. Flash the code to ESP8266 using Arduino IDE
2. Open Serial Monitor
3. Set baud rate to 115200 and line ending to Newline
4. Send commands: ON, OFF, BLINK

## Project Status
Initial version implemented using serial control.
Planned extensions include WiFi, HTTP/MQTT control, and modular
multi-file refactoring.
