
#include <unity.h>
#include "input.h"

void setUp() {}
void tearDown() {}

void forward_transitions()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::HUMIDITY),
        static_cast<int>(nextDisplayMode(DisplayMode::TEMPERATURE)));

    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::LIGHT),
        static_cast<int>(nextDisplayMode(DisplayMode::HUMIDITY)));

    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::MOTION),
        static_cast<int>(nextDisplayMode(DisplayMode::LIGHT)));
}

void forward_wraparound()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::TEMPERATURE),
        static_cast<int>(nextDisplayMode(DisplayMode::MOTION)));
}

void reverse_transitions()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::LIGHT),
        static_cast<int>(previousDisplayMode(DisplayMode::MOTION)));

    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::HUMIDITY),
        static_cast<int>(previousDisplayMode(DisplayMode::LIGHT)));

    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::TEMPERATURE),
        static_cast<int>(previousDisplayMode(DisplayMode::HUMIDITY)));
}

void reverse_wraparound()
{
    TEST_ASSERT_EQUAL_INT(
        static_cast<int>(DisplayMode::MOTION),
        static_cast<int>(previousDisplayMode(DisplayMode::TEMPERATURE)));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(forward_transitions);
    RUN_TEST(forward_wraparound);
    RUN_TEST(reverse_transitions);
    RUN_TEST(reverse_wraparound);
    return UNITY_END();
}
