#pragma once

#include <stdint.h>

enum class SystemState { ACTIVE, INACTIVE };

SystemState evaluateSystemState(SystemState currentState, bool motionDetected,
                                uint32_t elapsedTicks, uint32_t timeoutTicks);
