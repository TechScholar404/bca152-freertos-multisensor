
#include <unity.h>
#include "alarm.h"

void setUp() {}
void tearDown() {}

void below_lower_threshold()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(AlarmState::LOW_TEMPERATURE),
        static_cast<int>(evaluateTemperature(15.0f)));
}

void exactly_lower_threshold()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(AlarmState::NORMAL),
        static_cast<int>(evaluateTemperature(18.0f)));
}

void normal_temperature()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(AlarmState::NORMAL),
        static_cast<int>(evaluateTemperature(25.0f)));
}

void exactly_upper_threshold()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(AlarmState::NORMAL),
        static_cast<int>(evaluateTemperature(30.0f)));
}

void above_upper_threshold()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(AlarmState::HIGH_TEMPERATURE),
        static_cast<int>(evaluateTemperature(35.0f)));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(below_lower_threshold);
    RUN_TEST(exactly_lower_threshold);
    RUN_TEST(normal_temperature);
    RUN_TEST(exactly_upper_threshold);
    RUN_TEST(above_upper_threshold);
    return UNITY_END();
}
