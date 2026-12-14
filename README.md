# Real-Time Multisensor Room Monitoring System

**BCA152 — Laboratory Activity 1**

ESP32, ESP-IDF, FreeRTOS and Wokwi

## Project Overview

For Laboratory Activity 1, I developed a real-time room monitoring system using ESP32 and FreeRTOS. The system reads temperature, humidity, relative light level and motion, shows the selected measurement on an OLED display, and sounds a buzzer when the temperature is outside the normal range.

I used a rotary encoder to switch between the four display pages. The PIR sensor helps control the ACTIVE and INACTIVE states. After 15 seconds without motion, the display becomes inactive, and motion activates it again. I developed and tested the system using Wokwi simulation in Visual Studio Code.

## Features

- Periodic DHT22 temperature and humidity acquisition every two seconds.
- Analog light acquisition through the ESP32 ADC, expressed as a relative percentage.
- Four OLED pages: temperature, humidity, light and motion.
- Bidirectional rotary encoder navigation with wraparound.
- Temperature alarms below 18°C and above 30°C.
- Motion-based activation and a 15-second inactivity timeout.
- Five cooperating FreeRTOS tasks, data queues, event bits and a serial output mutex.
- Modular C++ source code, Unity unit tests and static analysis with Cppcheck.

## Learning Objectives

- Design a concurrent embedded application using FreeRTOS.
- Configure ESP32 GPIO, ADC, I²C and PWM peripherals.
- Implement periodic tasks, task priorities and blocking operations.
- Exchange sensor information safely using queues and synchronize shared resources.
- Implement and test deterministic navigation, alarm and state-machine logic.
- Verify functional behavior through simulation, unit testing and static analysis.
- Maintain meaningful Git milestones and technical documentation.

## System Architecture

The DHT22, LDR, PIR sensor and encoder provide inputs to the ESP32. The controller processes sensor readings and user actions, drives the OLED and buzzer, and reports diagnostic information through the serial terminal.

![Wokwi circuit](docs/images/wokwi-circuit.webp)

*Figure 1. Wokwi circuit showing the ESP32 DevKit, DHT22, LDR module, PIR sensor, rotary encoder, SSD1306 OLED and buzzer.*

![System architecture](docs/images/system-architecture.png)

*Figure 2. Hardware and software architecture showing sensor inputs, ESP32 processing and output devices.*

## FreeRTOS Architecture

The application is divided into five tasks that operate independently under the FreeRTOS scheduler. Sensor acquisition is periodic, display and alarm processing consume queued data, and input and motion tasks monitor user actions and occupancy.

![FreeRTOS task communication](docs/images/freertos-task-communication.png)

*Figure 3. Task communication through sensor queues, event-group bits, atomic display mode and the serial mutex.*

I added queue waits and task delays so that the tasks do not continuously occupy the CPU. The encoder and motion tasks have higher priorities to help them respond quickly to input and changes in the system state.

## Hardware / Simulated Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 DevKit | 1 | Main microcontroller and FreeRTOS task execution |
| DHT22 | 1 | Temperature and relative humidity sensing |
| LDR module | 1 | Analog light measurement |
| PIR motion sensor | 1 | Motion detection |
| SSD1306 OLED (128 × 64) | 1 | Measurement and alarm display |
| Rotary encoder | 1 | Display page navigation |
| Buzzer | 1 | Audible temperature alarm |
| Connecting wires | As needed | Signal, power and ground connections |

All components are represented in the Wokwi simulation. Physical hardware operation has not been independently verified.

## Pin Configuration

| Component | Signal | ESP32 connection |
|---|---|---|
| DHT22 | DATA | GPIO 4 |
| LDR module | AO | GPIO 34 (ADC1 channel 6) |
| PIR | OUT | GPIO 27 |
| Rotary encoder | CLK | GPIO 18 |
| Rotary encoder | DT | GPIO 19 |
| Rotary encoder | SW | GPIO 23 |
| SSD1306 OLED | SDA | GPIO 21 |
| SSD1306 OLED | SCL | GPIO 22 |
| Buzzer | PWM | GPIO 26 |

OLED communication uses I²C address `0x3C`. The encoder switch is configured as an input; navigation uses rotary direction rather than requiring the switch. All components share a common ground. Refer to `diagram.json` for the simulated power and signal connections.

## Task Design

| Task | Responsibility | Trigger / period | Priority | IPC | Typical blocked condition |
|---|---|---|---:|---|---|
| SensorTask | Read DHT22 and LDR; publish SensorData | 2 seconds | 2 | Queues, event group, mutex | Periodic delay / queue space |
| DisplayTask | Draw selected OLED page and alarm indication | Sensor updates and mode/state changes | 1 | Display queue, event group, atomic mode | Queue receive with timeout |
| InputTask | Decode rotary encoder direction and select page | 20 ms polling delay | 3 | Atomic mode, event group | Task delay |
| MotionTask | Detect PIR activity and manage inactivity timeout | 100 ms polling | 3 | Event group, mutex | Task delay |
| AlarmTask | Evaluate temperature and control buzzer | New sensor data | 2 | Alarm queue, event group, mutex | Queue receive |

I assigned priority 3 to InputTask and MotionTask because navigation and motion detection need to respond promptly. SensorTask and AlarmTask have priority 2, while DisplayTask has priority 1. The lower-priority display task can still run because the other tasks use delays or blocking waits.

SensorTask uses `vTaskDelayUntil()` to maintain an intended two-second sampling interval. A full queue or delayed task may affect that interval. The display also checks for mode or state changes independently of new sensor data.

## Inter-Task Communication

### Sensor queues

The `SensorData` structure holds temperature, humidity, relative light level and motion information. SensorTask sends copies of a measurement to two independent queues:

| Queue | Producer | Consumer | Capacity |
|---|---|---|---:|
| `displayQueue` | SensorTask | DisplayTask | 5 records |
| `alarmQueue` | SensorTask | AlarmTask | 5 records |

Separate queues allow the display and alarm tasks to receive their own copies of each sample rather than competing to remove records from a single queue.

### Event group

The `systemEvents` event group communicates the current system conditions.

| Event bit | Meaning when set | Set / cleared by | Read by |
|---|---|---|---|
| `EVENT_ACTIVE` (BIT0) | System is ACTIVE | RTOS initialization sets it; MotionTask sets on motion and clears after inactivity | MotionTask, InputTask, DisplayTask, AlarmTask |
| `EVENT_MOTION` (BIT1) | PIR motion is detected | MotionTask, according to PIR input | SensorTask, DisplayTask |
| `EVENT_ALARM` (BIT2) | Temperature is outside the normal range | AlarmTask sets for abnormal readings and clears for normal readings | DisplayTask |

The alarm bit represents the temperature condition; the buzzer is separately disabled while the system is INACTIVE.

### Synchronization and ownership

- `serialMutex` protects competing application log messages so that related output is printed together.
- `currentMode` is an atomic display-mode value written by InputTask and read by DisplayTask.
- DisplayTask owns OLED updates during normal task execution.
- AlarmTask controls the buzzer, while MotionTask owns the operating-state transitions.

## State Machine

![System state machine](docs/images/state-machine.png)

*Figure 4. ACTIVE and INACTIVE operating states, including the inactivity timeout and PIR-triggered reactivation.*

| State | Behavior |
|---|---|
| ACTIVE | OLED presents the selected page, encoder navigation is enabled and temperature alarms are permitted. |
| INACTIVE | OLED is blanked, navigation is ignored and the buzzer is muted. Sensor acquisition and PIR monitoring continue. |

The system starts ACTIVE. Motion maintains or restores ACTIVE and refreshes the inactivity timer. After 15 seconds without motion, the system transitions to INACTIVE. New PIR activity restores ACTIVE.

### Navigation

- Clockwise: Temperature → Humidity → Light → Motion → Temperature.
- Counterclockwise: Temperature → Motion → Light → Humidity → Temperature.

### Temperature alarm

| Temperature | Alarm state | Buzzer while ACTIVE |
|---|---|---|
| Below 18°C | LOW_TEMPERATURE | 1 kHz |
| 18°C to 30°C, inclusive | NORMAL | Off |
| Above 30°C | HIGH_TEMPERATURE | 3 kHz |

The temperature alarm is evaluated on each new sensor record.

## Repository Structure

```text
bca152-freertos-multisensor/
├── include/
│   ├── sensors.h
│   ├── display.h
│   ├── input.h
│   ├── alarm.h
│   ├── motion.h
│   ├── system_state.h
│   └── rtos_objects.h
├── src/
│   ├── main.cpp
│   ├── sensors.cpp
│   ├── display.cpp
│   ├── input.cpp
│   ├── alarm.cpp
│   ├── motion.cpp
│   ├── system_state.cpp
│   ├── rtos_objects.cpp
│   └── CMakeLists.txt
├── test/
│   ├── test_alarm/test_main.cpp
│   ├── test_navigation/test_main.cpp
│   └── test_state_machine/test_main.cpp
├── docs/
│   ├── images/
│   ├── wokwi-verification.md
│   ├── static-analysis.md
│   ├── fault-experiments.md
│   ├── requirements-traceability.md
│   └── laboratory-report.pdf
├── platformio.ini
├── diagram.json
├── wokwi.toml
└── README.md
```

This tree shows the main project files and intended documentation layout. Generated build files and other configuration files are omitted. The academic report is kept separately in `docs/laboratory-report.pdf`.

## Getting Started

### Prerequisites

- Visual Studio Code.
- PlatformIO IDE or PlatformIO Core.
- Git.
- Wokwi extension for VS Code.
- Native GCC/G++ toolchain for running host-based Unity tests (for example, MSYS2 UCRT64 on Windows).

Clone the project and open it in VS Code:

```bash
git clone https://github.com/TechScholar404/bca152-freertos-multisensor.git
cd bca152-freertos-multisensor
code .
```

The firmware uses the ESP-IDF framework and the `esp32dev` PlatformIO environment. Native unit tests use the separate `native` environment. On Windows, ensure the native compiler is available in PATH and that `gcc --version` and `g++ --version` run successfully.

## Building the Project

From the project root, build the ESP32 firmware:

```bash
pio run -e esp32dev
```

A successful build generates firmware and ELF files in `.pio/build/esp32dev/`. Use these outputs with the existing Wokwi configuration. The application serial output uses 115200 baud.

## Running the Wokwi Simulation

1. Build the ESP32 firmware.
2. Open the project in VS Code and start Wokwi using the command palette.
3. Check the Wokwi terminal for sensor readings and alarm status.
4. Trigger the PIR sensor to ensure the system is ACTIVE.
5. Adjust DHT22 temperature or humidity and the LDR light level.
6. Rotate the encoder in both directions to select the OLED pages.
7. Test temperatures below, within and above the normal range.
8. Allow the 15-second inactivity timeout, then trigger PIR motion again.

Repeat the PIR stimulus when needed during testing to prevent the interface from becoming inactive.

## Unit Testing

Run the hardware-independent Unity tests:

```bash
pio test -e native
```

| Test suite | Coverage | Recorded result |
|---|---|---|
| Alarm | Lower and upper boundaries, normal range and abnormal temperatures | 5/5 passed |
| Navigation | Forward and reverse transitions and wraparound | 4/4 passed |
| System state | Active/inactive transitions with motion and timeout | 4/4 passed |
| **Total** | **13 meaningful test cases** | **13/13 passed** |

On December 14, 2026, I confirmed that all 13 native unit tests passed. These tests check the program logic without needing an ESP32 or Wokwi. Hardware-related behavior is checked separately in the simulation.

## Static Code Analysis

Run Cppcheck through PlatformIO:

```bash
pio check -e esp32dev
```

During development, Cppcheck reported C-style casts in the older OLED implementation and unused-function findings. I migrated the OLED implementation to the ESP-IDF I²C master and LCD panel interfaces and checked whether the reported functions were actually used.

The last recorded Cppcheck run **PASSED** in 1.299 seconds with 0 high, 0 medium and 2 low-severity style findings. Cppcheck reported `initInput` and `InputTask` as unused in `src/input.cpp`. I checked `src/main.cpp` and found that `initInput()` is called on line 16 and `InputTask` is passed to `xTaskCreate()` on line 26. Therefore, I retained both functions as justified false positives. The run passed with two findings, not zero findings.

See [static analysis documentation](docs/static-analysis.md) for the findings and corrective actions.

## Functional Verification

I confirmed that all ten required Wokwi functional tests passed on December 14, 2026, including reverse navigation and audible buzzer operation. The table records the observed results. The separate verification record explains which observations are supported by screenshots and which I confirmed directly during testing.

| Test ID | Expected result | Recorded observation | Status |
|---|---|---|---|
| FT-01 | Temperature display updates | Serial measurements changed from 24.0°C to 26.7°C to 25.6°C; OLED showed 25.6°C. | PASS |
| FT-02 | Humidity display updates | OLED displayed 65.0%, following earlier readings of 40%. | PASS |
| FT-03 | Relative light changes | OLED displayed 78% and 98%. | PASS |
| FT-04 | Clockwise navigation | Temperature → Humidity → Light → Motion → Temperature. | PASS |
| FT-05 | Counterclockwise navigation | Temperature → Motion → Light → Humidity → Temperature, confirmed during testing. | PASS |
| FT-06 | Above 30°C activates alarm | OLED showed 55.8°C and ALARM; serial reported HIGH TEMPERATURE; buzzer sounded, confirmed during testing. | PASS |
| FT-07 | Normal temperature stops alarm | OLED showed 25.2°C without ALARM; buzzer stopped while ACTIVE, confirmed during testing. | PASS |
| FT-08 | PIR activates system | Serial reported Motion detected - ACTIVE. | PASS |
| FT-09 | Inactivity timeout | Serial reported No motion for 15 seconds - INACTIVE. | PASS |
| FT-10 | Motion while INACTIVE restores ACTIVE | ACTIVE message followed the inactivity timeout; OLED temperature page returned. | PASS |

![Finished system](docs/images/finished-system.webp)

*Figure 5. Finished Wokwi system displaying 25.6°C. The serial terminal records normal alarm conditions, the inactivity transition and subsequent motion-based reactivation.*

**Evidence note:** FT-05 images are reused clockwise screenshots arranged in reverse order as illustrations; the actual reverse test result is based on my confirmation during testing. I also confirmed the audio behavior in FT-06 and FT-07 during testing; still images cannot independently establish sound.

| Verification activity | Status |
|---|---|
| Wokwi functional tests | 10/10 passed (confirmed during testing) |
| ESP32 firmware build | SUCCESS (14.577 s) |
| Native Unity tests | 13/13 passed (confirmed during testing) |
| Cppcheck | PASSED (1.299 s): 0 high, 0 medium, 2 low style findings |
| Deliberate fault experiments | Incomplete evidence; see separate record |

The results above were recorded before the latest deliberate fault-experiment attempts. FE-01 has partial evidence; FE-02 and FE-03 still need actual observations. The original task delays, priorities and mutex protection must be confirmed restored, followed by another firmware build, native test run and static analysis.

See the [Wokwi verification record](docs/wokwi-verification.md), [requirements traceability](docs/requirements-traceability.md), [fault experiments](docs/fault-experiments.md), and [academic laboratory report](docs/laboratory-report.pdf).

## Engineering Decisions

- **Modular design:** Each subsystem has a dedicated source/header pair, separating hardware access from testable application logic.
- **Periodic acquisition:** A two-second sampling interval provides regular environmental updates without continuous sensor reads.
- **Independent queues:** Each consumer receives its own sensor snapshot, reducing shared-data races and unintended competition between consumers.
- **Event bits:** Boolean motion, active-state and alarm conditions are shared without placing unrelated sensor values in the event group.
- **Serial mutex:** Related diagnostic messages are protected from interleaving during concurrent task execution.
- **OLED driver migration:** The legacy I²C and deprecated SSD1306 component APIs were replaced with ESP-IDF's I²C master and ESP LCD SSD1306 interfaces.
- **Display responsiveness:** The display checks mode and state changes independently of the two-second sensor sampling interval, reducing navigation latency.
- **Deterministic tests:** Pure navigation, temperature and state logic can be tested with native Unity independently of the simulator.

## Limitations

- This project is verified using simulation; electrical behavior, sensor calibration, power consumption and physical hardware reliability require additional testing.
- The LDR value is a relative percentage, not a calibrated lux measurement.
- Alarm timing depends on the sensor sampling period and task scheduling; no hard real-time deadline guarantee has been established.
- The INACTIVE state blanks the interface and mutes the buzzer but does not implement ESP32 deep sleep.
- The present threshold policy does not implement alarm hysteresis or explicit stale-data validity reporting.
- Wokwi functional checks passed, but the remaining fault-experiment observations and verification after restoring the normal code must still be completed.

## Future Improvements

- Validate the design on physical ESP32 hardware.
- Calibrate the LDR and add measurement-validity and sensor-failure indicators.
- Introduce adjustable temperature thresholds and hysteresis.
- Measure task execution time, latency, stack usage and queue occupancy.
- Improve power consumption with appropriate peripheral and sleep management.
- Add automated firmware builds, native tests and static checks through continuous integration.

## References and Acknowledgments

- [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [FreeRTOS](https://www.freertos.org/)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [Wokwi Documentation](https://docs.wokwi.com/)
- [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity)
- [Cppcheck](https://cppcheck.sourceforge.io/)
- [DHT sensor driver — zorxx/dht](https://github.com/zorxx/dht)

Developed by Kate Alexia Pansoy for BCA152 Laboratory Activity 1 under the guidance of Paul Rodolf P. Castor. I used the course laboratory guide and the documentation listed above to help me develop and test the project.
