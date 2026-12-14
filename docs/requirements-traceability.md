# Requirements Traceability Matrix

BCA152 — Laboratory Activity 1: Real-Time Multisensor Room Monitoring System

Updated December 14, 2026. Implementation names follow the documented modular firmware design. The final Wokwi functional results incorporate the developer's confirmation; the final native test rerun was confirmed by the developer as 13/13 passed.

| Requirement | Required behavior | Implementation | Verification | Status |
|---|---|---|---|---|
| FR-01 | Periodic temperature measurement | SensorTask / sensors.cpp; DHT22 | FT-01 | PASS |
| FR-02 | Periodic humidity measurement | SensorTask / sensors.cpp; DHT22 | FT-02 | PASS |
| FR-03 | Relative ambient-light measurement | SensorTask / sensors.cpp; ADC1 channel 6 | FT-03 | PASS |
| FR-04 | Detect PIR motion | MotionTask / motion.cpp; EVENT_MOTION | FT-08, FT-10 | PASS |
| FR-05 | Display one selected measurement at a time | DisplayTask / display.cpp; display queue and currentMode | FT-01–FT-05; OLED page images | PASS |
| FR-06 | Bidirectional encoder navigation | InputTask / input.cpp; nextDisplayMode and previousDisplayMode | Navigation unit tests (4 cases); FT-04, FT-05 | PASS (Wokwi) |
| FR-07 | Alarm outside normal temperature range | AlarmTask / alarm.cpp; evaluateTemperature; EVENT_ALARM and buzzer | Alarm unit tests (5 cases); FT-06, FT-07 | PASS (required Wokwi checks) |
| FR-08 | Support ACTIVE and INACTIVE states | MotionTask, system_state.cpp, EVENT_ACTIVE | State unit tests (4 cases); FT-08–FT-10 | PASS (Wokwi) |
| FR-09 | Automatic inactivity after timeout | MotionTask / system_state.cpp; 15 s inactivity timer | State unit tests; FT-09 | PASS (Wokwi) |
| FR-10 | Motion automatically restores ACTIVE | MotionTask / system_state.cpp; EVENT_ACTIVE | State unit tests; FT-10 | PASS (Wokwi) |

## Evidence and boundaries

- [Wokwi functional verification](wokwi-verification.md): 10/10 required tests reported passed.
- FT-05 reverse navigation and FT-06/07 audible alarm behavior are developer-confirmed, not independently established by still images.
- The high-temperature and normal-recovery scenarios were exercised in Wokwi; the low-temperature boundary is covered by native alarm tests. No separate final low-temperature simulation observation is recorded here.
- All 13 native tests passed on the final rerun, as confirmed by the developer on December 14, 2026. Raw terminal output was not supplied.
- [Static analysis](static-analysis.md) and [fault experiments](fault-experiments.md) record additional quality and engineering checks. Their remaining work is tracked in the [submission checklist](final-submission-checklist.md).
