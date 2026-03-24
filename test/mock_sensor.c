#include "mock_sensor.h"

#include <stdbool.h>
#include <stdio.h>

/** @brief 次回のモック呼び出しで返す値。 */
static int expected_return_value;
/** @brief テストが登録した期待呼び出し回数。 */
static int expect_call_count;
/** @brief 実際にモックが呼び出された回数。 */
static int actual_call_count;
/** @brief 複数引数版モックで期待するチャネル番号。 */
static int expected_channel;
/** @brief 複数引数版モックで期待する補正値。 */
static int expected_offset;
/** @brief 複数引数版モックが返す値。 */
static int expected_return_value_with_offset;
/** @brief 複数引数版モックの期待呼び出し回数。 */
static int expect_call_count_with_offset;
/** @brief 複数引数版モックの実呼び出し回数。 */
static int actual_call_count_with_offset;
/** @brief モック検証中に見つかった失敗件数。 */
static int failure_count;

static void mock_sensor_fail(const char *message)
{
    failure_count++;
    fprintf(stderr, "mock_sensor failure: %s\n", message);
}

static void mock_sensor_fail_int(const char *label, int expected, int actual)
{
    failure_count++;
    fprintf(stderr,
            "mock_sensor failure: %s (expected=%d, actual=%d)\n",
            label,
            expected,
            actual);
}

/**
 * @brief モックが期待どおりの回数呼ばれたか確認します。
 */
void mock_sensor_Verify(void)
{
    if (expect_call_count != actual_call_count) {
        mock_sensor_fail_int("sensor_read_raw call count mismatch", expect_call_count, actual_call_count);
    }

    if (expect_call_count_with_offset != actual_call_count_with_offset) {
        mock_sensor_fail_int("sensor_read_raw_with_offset call count mismatch",
                             expect_call_count_with_offset,
                             actual_call_count_with_offset);
    }
}

/**
 * @brief モック内部の状態を初期化します。
 */
void mock_sensor_Init(void)
{
    expected_return_value = 0;
    expect_call_count = 0;
    actual_call_count = 0;
    expected_channel = 0;
    expected_offset = 0;
    expected_return_value_with_offset = 0;
    expect_call_count_with_offset = 0;
    actual_call_count_with_offset = 0;
    failure_count = 0;
}

/**
 * @brief モックの終了処理として期待値検証を行います。
 */
void mock_sensor_Destroy(void)
{
    mock_sensor_Verify();
}

int mock_sensor_FailureCount(void)
{
    return failure_count;
}

bool mock_sensor_HasFailures(void)
{
    return failure_count != 0;
}

/**
 * @brief `sensor_read_raw()` の期待戻り値を登録します。
 *
 * @param cmock_to_return モック呼び出し時に返す値。
 */
void sensor_read_raw_ExpectAndReturn(int cmock_to_return)
{
    expected_return_value = cmock_to_return;
    expect_call_count++;
}

/**
 * @brief `sensor_read_raw_with_offset()` の期待引数と戻り値を登録します。
 *
 * @param channel 期待するチャネル番号。
 * @param offset 期待する補正値。
 * @param cmock_to_return モック呼び出し時に返す値。
 */
void sensor_read_raw_with_offset_ExpectAndReturn(int channel, int offset, int cmock_to_return)
{
    expected_channel = channel;
    expected_offset = offset;
    expected_return_value_with_offset = cmock_to_return;
    expect_call_count_with_offset++;
}

/**
 * @brief テストで使用するセンサーインターフェースのモック実装です。
 *
 * @return 事前に設定されたモックの戻り値。
 */
int sensor_read_raw(void)
{
    if (actual_call_count >= expect_call_count) {
        mock_sensor_fail("sensor_read_raw called more times than expected");
    }

    actual_call_count++;
    return expected_return_value;
}

/**
 * @brief 複数引数を持つセンサーインターフェースのモック実装です。
 *
 * @param channel テスト対象から渡されたチャネル番号。
 * @param offset テスト対象から渡された補正値。
 * @return 事前に設定されたモックの戻り値。
 */
int sensor_read_raw_with_offset(int channel, int offset)
{
    if (actual_call_count_with_offset >= expect_call_count_with_offset) {
        mock_sensor_fail("sensor_read_raw_with_offset called more times than expected");
    }

    if (expected_channel != channel) {
        mock_sensor_fail_int("sensor_read_raw_with_offset channel mismatch", expected_channel, channel);
    }

    if (expected_offset != offset) {
        mock_sensor_fail_int("sensor_read_raw_with_offset offset mismatch", expected_offset, offset);
    }

    actual_call_count_with_offset++;
    return expected_return_value_with_offset;
}
