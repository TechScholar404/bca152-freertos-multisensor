# Static Code Analysis

BCA152 — Laboratory Activity 1

## Tool and Procedure

Static code analysis was performed using Cppcheck through
PlatformIO.

Run from the project root:

```powershell
pio check -e esp32dev
```

Cppcheck evaluates the application source code for potential
defects, unused functions, and coding-style issues.

## Recorded Findings During Development

| Finding | File / Historical Line | Severity | Cause / Interpretation | Resolution |
|---|---|---|---|---|
| unusedFunction: evaluateSystemState | src/system_state.cpp:3–4 | Low / Style | Function references across source files were not recognized. | Verified calls in motion.cpp. |
| unusedFunction: initialization and task entry points | src/alarm.cpp, src/display.cpp, src/input.cpp, src/motion.cpp, src/rtos_objects.cpp, src/sensors.cpp | Low / Style | Functions are called across source files or registered as FreeRTOS tasks. | Reviewed initialization calls and task registration. |
| cstyleCast: pointer casting | src/display.cpp:64, 68, 73, 77, 82, 86, 91, 100 | Low / Style | C-style pointer conversions in the original OLED implementation. | Migrated the display implementation to the updated ESP-IDF driver. |

## Development Analysis Result

An earlier development analysis reported 20 low-severity
style findings, with zero high- or medium-severity findings.

Following code improvements and OLED driver migration,
a subsequent development analysis reported no defects.

The final analysis was performed again after the latest
firmware modifications.

## Final Static Analysis Result

Date: December 14, 2026

| Check | Final Observation |
|---|---|
| Environment | esp32dev |
| Analysis tool | Cppcheck |
| Command completed | SUCCESS |
| High severity | 0 |
| Medium severity | 0 |
| Low severity | 2 |
| Total findings | 2 |
| Execution time | 1.299 seconds |
| Final status | PASSED |

## Final Findings and Justification

| Finding | File / Line | Severity | Justification | Disposition |
|---|---|---|---|---|
| unusedFunction: initInput | src/input.cpp:15 | Low / Style | Called directly in src/main.cpp:16. | Justified false positive |
| unusedFunction: InputTask | src/input.cpp:68 | Low / Style | Registered through xTaskCreate in src/main.cpp:26. | Justified false positive |

## Verification of Function References

The following PowerShell command was executed to verify
that both functions are referenced in the application:

```powershell
Get-ChildItem src -Filter *.cpp -Recurse |
    Select-String -Pattern 'initInput|InputTask'
```

Actual output:

```text
src\input.cpp:15:void initInput()
src\input.cpp:68:void InputTask(void *pvParameters)
src\main.cpp:16:    initInput();
src\main.cpp:26:    xTaskCreate(InputTask, "InputTask", 4096, NULL, 3, NULL);
```

The results confirm that initInput() initializes the input
subsystem and InputTask() is registered as a FreeRTOS task.

Both unusedFunction findings are therefore justified as
cross-translation-unit analysis false positives.

No firmware modifications or additional diagnostic
suppressions were necessary.

## Final Verification Summary

| Verification | Result |
|---|---|
| ESP32 firmware build | SUCCESS |
| Firmware build duration | 14.577 seconds |
| Native unit tests | 13/13 PASSED |
| Wokwi functional tests | 10/10 PASSED |
| Static code analysis | PASSED |
| Static analysis findings reviewed | Completed |

## Conclusion

The final static code analysis passed with zero high-severity
and zero medium-severity findings. The two remaining
low-severity findings were reviewed and justified using
actual source-code references.

The results indicate that the application passed the
configured static analysis checks. The remaining diagnostics
are documented rather than hidden or suppressed.

The native unit tests and Wokwi functional tests also passed,
supporting the verification of the implemented system.