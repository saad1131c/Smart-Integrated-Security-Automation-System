# CSE-316 Microcontroller Project

A collection of three microcontroller-based embedded systems developed for the CSE-316 course. The projects span both AVR C (ATmega) and Arduino platforms and demonstrate interrupt handling, sensor interfacing, EEPROM storage, and peripheral control.

---

## Projects

### 1. Biometric Attendance System

An Arduino-based fingerprint attendance system that logs timestamped attendance records to EEPROM.

**Hardware:**
- Arduino (Uno/Mega)
- R305 Optical Fingerprint Sensor (UART via SoftwareSerial on pins 2, 3)
- DS3231 RTC Module (I2C)
- 16x2 LCD (LiquidCrystal on pins 8–13)
- Buzzer (pin 5)
- 4 navigation buttons: Register/Back (A0), Delete/OK (A1), Forward (A2), Reverse (A3)

**Features:**
- Enroll and delete fingerprint templates (up to 10 users)
- Records date and time of each attendance event into EEPROM (7 bytes per record: HH MM SS DD MM YY YY)
- Displays live clock on LCD while idle
- Download attendance log over Serial Monitor
- Full system reset via button combo on power-up

**Key files:**
- [Biometric.ino](attendance_system/Biometric_main/Biometric.ino) — main sketch
- [Adafruit_Fingerprint.h](attendance_system/Biometric_main/Adafruit_Fingerprint.h) — fingerprint sensor driver
- [RTClib.h](attendance_system/Biometric_main/RTClib.h) — DS3231 RTC library

---

### 2. IR Sensor + Door Control

An ATmega AVR C program that uses an external interrupt (INT2) triggered by an IR sensor to control a door/actuator (connected to PORTB.0).

**Hardware:**
- ATmega microcontroller (1 MHz internal clock)
- IR sensor on INT2 pin
- Actuator/relay/servo on PB0

**Features:**
- On startup: performs two short pulses on PB0 (initialization sequence)
- Enters low-power wait loop; on IR trigger (falling edge on INT2), fires the same pulse sequence and resets
- Uses AVR external interrupt (INT2, falling-edge triggered)


---

### 3. Three-Sensor + Fan Control

An ATmega AVR C program that integrates three sensors — a temperature sensor (LM35 via ADC), a fire sensor, and a PIR/intruder sensor — with an LCD display and automatic fan control.

**Hardware:**
- ATmega microcontroller (1 MHz internal clock)
- LM35 temperature sensor on ADC channel 0 (internal Vref 2.56 V)
- Fire sensor on INT0 (falling-edge interrupt)
- PIR / intruder sensor on INT1 (falling-edge interrupt)
- 16x2 LCD (4-bit mode via lcd.h, PORTD)
- Fan/relay on PB0

**Features:**
- Continuously reads and displays temperature in Celsius on LCD
- Auto fan ON when temperature > 31 °C, OFF when it drops below 31 °C
- Fire alert: displays "FIRE DETECTED!" on INT0 trigger
- Intruder alert: displays "INTRUDER!" on INT1 trigger
- All sensor events handled via ISR priority flags

---

## Tools & Environment

| Project | Platform | Language | IDE / Toolchain |
|---|---|---|---|
| Attendance System | Arduino | C++ (Arduino) | Arduino IDE |
| Sensors (Temperature, Fire, IR , Servo Motor) | ATmega (AVR) | C | AVR-GCC / Proteus |

---

