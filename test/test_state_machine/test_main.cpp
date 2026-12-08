
#include <unity.h>
#include "system_state.h"

void setUp() {}
void tearDown() {}

void active_no_timeout()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(SystemState::ACTIVE),
        static_cast<int>(evaluateSystemState(
            SystemState::ACTIVE, false, 14999, 15000)));
}

void active_timeout()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(SystemState::INACTIVE),
        static_cast<int>(evaluateSystemState(
            SystemState::ACTIVE, false, 15000, 15000)));
}

void inactive_no_motion()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(SystemState::INACTIVE),
        static_cast<int>(evaluateSystemState(
            SystemState::INACTIVE, false, 0, 15000)));
}

void inactive_motion()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(SystemState::ACTIVE),
        static_cast<int>(evaluateSystemState(
            SystemState::INACTIVE, true, 0, 15000)));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(active_no_timeout);
    RUN_TEST(active_timeout);
    RUN_TEST(inactive_no_motion);
    RUN_TEST(inactive_motion);
    return UNITY_END();
}
