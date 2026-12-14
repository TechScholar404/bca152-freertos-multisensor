
#include "system_state.h"

SystemState evaluateSystemState(SystemState currentState, bool motionDetected,
                                uint32_t elapsedTicks, uint32_t timeoutTicks)
{
    if (motionDetected) return SystemState::ACTIVE;

    if (currentState == SystemState::INACTIVE || elapsedTicks >= timeoutTicks)
        return SystemState::INACTIVE;

    return SystemState::ACTIVE;
}
