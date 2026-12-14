# Wokwi Functional Verification

**Project:** Real-Time Multisensor Room Monitoring System  
**Course:** BCA152 — Laboratory Activity 1  
**Environment:** ESP32 DevKit, ESP-IDF, FreeRTOS, Wokwi simulation  
**Record updated:** December 14, 2026

## Functional Test Results

| Test ID | Input / Stimulus | Expected Result | Actual Result | Status |
|---|---|---|---|---|
| FT-01 | Change DHT22 temperature | Displayed temperature updates | Serial readings changed from 24.0°C to 26.7°C and 25.6°C. OLED displayed 25.6°C. | PASS |
| FT-02 | Set DHT22 humidity to 65% | Displayed humidity updates | OLED displayed HUMIDITY: 65.0%. Earlier serial readings showed 40%. | PASS |
| FT-03 | Adjust LDR illumination | Relative light percentage changes | OLED displayed 78% and 98% after illumination adjustments. | PASS |
| FT-04 | Rotate encoder clockwise | Temperature → Humidity → Light → Motion → Temperature | Submitted OLED screenshots show the five pages in forward order, including wraparound. Earlier serial logs also showed clockwise transitions. | PASS |
| FT-05 | Rotate encoder counterclockwise | Temperature → Motion → Light → Humidity → Temperature | The developer confirmed reverse navigation and wraparound on the final firmware on December 14, 2026. Earlier serial logs also showed the reverse sequence. The accompanying page images are illustrative copies of the clockwise screenshots. | PASS |
| FT-06 | Set temperature above 30°C while ACTIVE | High-temperature alarm activates and buzzer sounds | OLED showed 55.8°C and ALARM, and the serial terminal reported HIGH TEMPERATURE. The developer confirmed that the buzzer sounds at high temperature while ACTIVE on December 14, 2026. | PASS |
| FT-07 | Return temperature to the normal range after FT-06 | Alarm clears and buzzer stops | Temperature returned to 25.2°C and the OLED ALARM label was absent after reactivation. The developer confirmed that the buzzer stops at normal temperature while ACTIVE on December 14, 2026. The screenshot contains a historical HIGH TEMPERATURE line. | PASS |
| FT-08 | Trigger PIR sensor | System becomes ACTIVE | Serial terminal displayed Motion detected - ACTIVE. | PASS |
| FT-09 | Allow 15 seconds without motion | System becomes INACTIVE | Serial terminal displayed No motion for 15 seconds - INACTIVE. | PASS |
| FT-10 | Trigger PIR while INACTIVE | System returns to ACTIVE | ACTIVE message followed the inactivity timeout; the OLED temperature page was visible again. | PASS |

## Screenshot Evidence

### FT-01 — Temperature verification

![Temperature verification](images/ft-01-temperature.webp)

OLED temperature reading of 25.6°C with changing serial temperature readings.

### FT-02 — Humidity verification

![Humidity verification](images/ft-02-humidity.webp)

OLED humidity reading of 65.0%.

### FT-03 — Light verification

![Light at 78%](images/ft-03-light.webp)

![Light at 98%](images/ft-03-light-98.webp)

The relative light reading changes from 78% to 98%.

### FT-04 — Clockwise navigation

**Step 1: Temperature (start)**

![Temperature (start)](images/ft-04-clockwise-01-temperature.webp)

**Step 2: Humidity**

![Humidity](images/ft-04-clockwise-02-humidity.webp)

**Step 3: Light**

![Light](images/ft-04-clockwise-03-light.webp)

**Step 4: Motion**

![Motion](images/ft-04-clockwise-04-motion.webp)

**Step 5: Temperature (wraparound)**

![Temperature (wraparound)](images/ft-04-clockwise-05-wraparound.webp)

### FT-05 — Counterclockwise navigation reference

**Evidence limitation:** These five images are unchanged copies from the clockwise sequence, reordered only to illustrate the expected counterclockwise traversal. They are not independently captured reverse-direction test results. The developer separately confirmed reverse navigation and wraparound on the final firmware on December 14, 2026; the PASS result is based on that confirmation, not on these reordered images.

**Expected step 1: Temperature (start)**

![Reference: Temperature (start)](images/ft-05-counterclockwise-01-temperature.webp)

**Expected step 2: Motion**

![Reference: Motion](images/ft-05-counterclockwise-02-motion.webp)

**Expected step 3: Light**

![Reference: Light](images/ft-05-counterclockwise-03-light.webp)

**Expected step 4: Humidity**

![Reference: Humidity](images/ft-05-counterclockwise-04-humidity.webp)

**Expected step 5: Temperature (wraparound)**

![Reference: Temperature (wraparound)](images/ft-05-counterclockwise-05-wraparound.webp)

### FT-06 — High-temperature alarm

![High-temperature alarm](images/ft-06-alarm-active.webp)

Temperature at 55.8°C with ALARM displayed and HIGH TEMPERATURE reported while ACTIVE. The developer separately confirmed audible buzzer activation while ACTIVE. The still image documents the visual and serial indicators, not the sound.

### FT-07 — Normal-temperature recovery

![Normal-temperature recovery](images/ft-07-alarm-normal.webp)

Temperature at 25.2°C with the ALARM indicator absent after a PIR reactivation. The screenshot still contains a prior HIGH TEMPERATURE message. The developer separately confirmed the buzzer stops after restoring normal temperature while ACTIVE. A fresh NORMAL serial line is not visible in this particular screenshot.

### FT-08, FT-09 and FT-10 — PIR and system state

![Finished system and state transitions](images/finished-system.webp)

OLED displays 25.6°C. The serial terminal records normal temperature conditions, the 15-second inactivity timeout and PIR-triggered reactivation.

## Completion Checklist

- [x] FT-01 — Temperature updates.
- [x] FT-02 — Humidity updates.
- [x] FT-03 — Relative light changes.
- [x] FT-04 — Clockwise navigation including wraparound.
- [x] FT-05 — Counterclockwise navigation confirmed by the developer.
- [x] FT-06 — Buzzer activation confirmed by the developer.
- [x] FT-07 — Buzzer stops at normal temperature while ACTIVE, confirmed by the developer.
- [x] FT-08 — PIR activates system.
- [x] FT-09 — Inactivity timeout after 15 seconds.
- [x] FT-10 — PIR reactivates system.

## Summary

| Result | Count |
|---|---:|
| Total functional tests | 10 |
| Passed | 10 |
| Pending confirmation | 0 |
| Confirmed failures | 0 |

**Documented functional test progress: 100% (10/10).** FT-05 through FT-07 include developer-confirmed observations; still images cannot independently establish rotation direction or audible behavior. All ten required Wokwi functional tests are reported passed. Separately, the developer confirmed all 13 native unit tests passed on the final rerun. The final firmware build and static-analysis reruns remain pending. Physical hardware verification is not covered.
