#include <stdio.h>

#include "mock_sensor.h"
#include "temperature.h"

static int tests_run;
static int tests_failed;

static void test_set_up(void)
{
    mock_sensor_Init();
}

static void test_tear_down(void)
{
    mock_sensor_Verify();
}

static void assert_equal_int(const char *test_name, int expected, int actual)
{
    if (expected == actual) {
        return;
    }

    tests_failed++;
    fprintf(stderr, "%s failed: expected %d, actual %d\n", test_name, expected, actual);
}

static void run_test(const char *test_name, void (*test_fn)(void))
{
    int failures_before;

    tests_run++;
    test_set_up();
    failures_before = mock_sensor_FailureCount();
    test_fn();
    test_tear_down();

    if (mock_sensor_FailureCount() != failures_before) {
        tests_failed++;
        fprintf(stderr, "%s failed due to mock verification errors\n", test_name);
    }

    mock_sensor_Destroy();
}

static void test_temperature_read_celsius_converts_raw_value(void)
{
    sensor_read_raw_ExpectAndReturn(253);

    assert_equal_int(__func__, 25, temperature_read_celsius());
}

static void test_temperature_read_celsius_returns_error_when_sensor_fails(void)
{
    sensor_read_raw_ExpectAndReturn(-1);

    assert_equal_int(__func__, -1, temperature_read_celsius());
}

static void test_temperature_read_celsius_for_channel_passes_multiple_arguments(void)
{
    sensor_read_raw_with_offset_ExpectAndReturn(2, 7, 318);

    assert_equal_int(__func__, 31, temperature_read_celsius_for_channel(2, 7));
}

int main(void)
{
    run_test("test_temperature_read_celsius_converts_raw_value",
             test_temperature_read_celsius_converts_raw_value);
    run_test("test_temperature_read_celsius_returns_error_when_sensor_fails",
             test_temperature_read_celsius_returns_error_when_sensor_fails);
    run_test("test_temperature_read_celsius_for_channel_passes_multiple_arguments",
             test_temperature_read_celsius_for_channel_passes_multiple_arguments);

    if (tests_failed != 0) {
        fprintf(stderr, "%d of %d tests failed\n", tests_failed, tests_run);
        return 1;
    }

    printf("%d tests passed\n", tests_run);
    return 0;
}
