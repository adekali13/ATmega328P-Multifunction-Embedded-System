# ATmega328P Multifunction Embedded System

A standalone AVR-based academic prototype integrating environmental sensing, ultrasonic ranging, inertial sensing, analog acquisition, motor control and a local LCD interface. Developed during the 2022–2023 academic year at the École Nationale Polytechnique d'Oran (ENPO-MA), Algeria.

**Technologies:** ATmega328P · Arduino-style C/C++ · Proteus ISIS · ADC · I²C · PWM · GPIO · LCD · Sensor integration

<p align="center">
  <img src="images/breadboard-prototype.jpg" width="780" alt="Original assembled breadboard prototype, with sensors, motor driver and LCD showing CARTE MULTI FONCTION">
</p>

*Original prototype photograph from the academic report.*

## Project objective

Design and prototype a multifunction embedded system around a standalone ATmega328P microcontroller. The system consolidates five functions into a single interface:

| Function | Hardware | Documented implementation |
| --- | --- | --- |
| Temperature and humidity | DHT11 | Digital measurements displayed on the LCD |
| Distance measurement | Ultrasonic module | Trigger pulse and echo pulse-width measurement |
| Tilt/orientation | GY-521 / MPU-6050 | X/Y angle indicators over I²C |
| Relative light level | LDR and resistor divider | ADC readings mapped to a 0–100% display (not calibrated lux) |
| DC motor control | L293D H-bridge, potentiometer and push button | PWM duty-cycle command and direction selection (not measured RPM) |

## System architecture

```mermaid
flowchart LR
    DHT[DHT11] --> MCU[ATmega328P]
    US[Ultrasonic sensor] <-->|Trigger / Echo| MCU
    IMU[MPU-6050] <-->|I2C| MCU
    LDR[LDR divider] -->|ADC| MCU
    POT[Potentiometer / buttons] --> MCU
    MCU -->|4-bit interface| LCD[16x2 LCD]
    MCU -->|PWM / GPIO| H[L293D H-bridge]
    H --> MOTOR[DC motor]
```

The schematic uses a 7805 regulator, an input diode and capacitors for the logic supply, with a separate motor supply connection at the driver. The photo shows the system physically assembled on a breadboard; a startup message is visible on the LCD.

## Hardware design

[View the original Proteus schematic (PDF)](docs/schematic.pdf).

The table below records signals visible in the schematic, using the MCU port names rather than assuming a particular board or Arduino core configuration.

| Module | ATmega328P signal(s) |
| --- | --- |
| DHT11 | PB0 |
| Ultrasonic sensor | PC2 (TRIG), PC3 (ECHO) |
| MPU-6050 | PC4 (SDA), PC5 (SCL) |
| LDR | PC0 (ADC0) |
| Motor-speed potentiometer | PC1 (ADC1) |
| L293D | PD3 (PWM-capable EN), PD4 (IN1), PD5 (IN2) |
| LCD | PB5 (RS), PB4 (E), PB3/PB2/PB1/PD7 (D4–D7) |
| Push-button inputs | PD0, PD1 |

## Firmware

The recovered Arduino-style C/C++ sketch is organized into six source files. The main program initializes the LCD, GPIO, DHT11 and MPU-6050, then selects one of five operating modes using a push button and a modulo-5 software menu.

[Main Arduino sketch](firmware/MINI_PROJECT/MINI_PROJECT.ino)

| Routine | Source file | Implementation evidence |
| --- | --- | --- |
| `setup()` / `loop()` | [MINI_PROJECT.ino](firmware/MINI_PROJECT/MINI_PROJECT.ino) | Initialization and five-mode menu |
| `d2dht()` | [temperature.ino](firmware/MINI_PROJECT/temperature.ino) | [Temperature and humidity](firmware-evidence/temperature-humidity.png) |
| `diss()` | [distance.ino](firmware/MINI_PROJECT/distance.ino) | [Ultrasonic distance](firmware-evidence/ultrasonic-distance.png) |
| `gyr()` | [gyroscope0-.ino](firmware/MINI_PROJECT/gyroscope0-.ino) | [IMU angles](firmware-evidence/imu-angles.png) |
| `lummm()` | [lumm.ino](firmware/MINI_PROJECT/lumm.ino) | [Relative light](firmware-evidence/light-level.png) |
| `mott()` | [motteure.ino](firmware/MINI_PROJECT/motteure.ino) | [Motor control](firmware-evidence/dc-motor-control.png) |

### Build preparation

Open `firmware/MINI_PROJECT/MINI_PROJECT.ino` in the Arduino IDE. Keep the six sketch tabs in the same directory.

Required libraries:

- LiquidCrystal and Wire (standard Arduino libraries).
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) with its required dependencies (the API used in the original sketch).
- [MPU6050_tockn](https://github.com/tockn/MPU6050_tockn).

Select an ATmega328P-compatible board/core configuration that matches the actual microcontroller clock, fuse settings and programming method. The original project does not record the exact core or library versions. Verify the build before any upload to physical hardware.

### Source preservation and verification

The supplied source logic and filenames have been preserved. One stray `D` following a print statement in `motteure.ino` was removed to resolve a syntax error. Line endings were normalized. The combined sketch passed a host C++ syntax check using minimal Arduino and library API stubs. This is not a full Arduino/AVR compilation or hardware test.

The historic screenshots remain unchanged. Review motor stop behavior on mode transitions, button edge handling and safe direction changes before energizing the motor.

## Engineering review

The project demonstrates microcontroller peripheral integration, analog and digital sensing, I²C communications, user-interface development, PWM motor control and physical prototyping.

Suggested enhancements for a future firmware revision:

- Handle unsuccessful DHT readings and ultrasonic no-echo events explicitly.
- Replace blocking delays with timer-driven scheduling where practical and debounce buttons with edge detection.
- Refresh the IMU data before reading angles; establish a calibration procedure.
- Label LDR output as relative light level and motor output as commanded duty cycle unless calibrated measurements or feedback are added.
- Confirm MCU clock settings, supply decoupling, component voltage compatibility and motor-driver current limits before further hardware testing.

## Evidence and scope

The original schematic, six recovered firmware source files, five historical firmware screenshots, and a breadboard photograph are available here. The project is documented at prototype level; no new functional tests, calibration results, measured accuracy, or production readiness are claimed.

**Author:** Aymen Dekali — academic project, Electronics and Embedded Systems, ENPO-MA (2022–2023).
