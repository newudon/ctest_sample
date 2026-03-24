#ifndef MOCK_SENSOR_H
#define MOCK_SENSOR_H

#include <stdbool.h>

#include "sensor.h"

/**
 * @brief 設定したモック期待値がすべて消費されたか検証します。
 */
void mock_sensor_Verify(void);

/**
 * @brief 各テストケースの前にモック状態を初期化します。
 */
void mock_sensor_Init(void);

/**
 * @brief モックの終了処理として検証を実行します。
 */
void mock_sensor_Destroy(void);

/**
 * @brief モック内部で検出した失敗件数を返します。
 *
 * @return 失敗件数。
 */
int mock_sensor_FailureCount(void);

/**
 * @brief モック内部で失敗を検出したか返します。
 *
 * @return 失敗があれば `true`。
 */
bool mock_sensor_HasFailures(void);

/**
 * @brief 次回の `sensor_read_raw()` 呼び出し結果を設定します。
 *
 * @param cmock_to_return モック関数が返す値。
 */
void sensor_read_raw_ExpectAndReturn(int cmock_to_return);

/**
 * @brief 次回の `sensor_read_raw_with_offset()` 呼び出し期待値を設定します。
 *
 * @param channel 期待するチャネル番号。
 * @param offset 期待する補正値。
 * @param cmock_to_return モック関数が返す値。
 */
void sensor_read_raw_with_offset_ExpectAndReturn(int channel, int offset, int cmock_to_return);

#endif
