#ifndef SENSOR_H
#define SENSOR_H

/**
 * @brief 温度センサーから生の値を読み取ります。
 *
 * 本来の実装では、10 倍スケールされた値を返すことを想定しています。
 * たとえば `253` は `25.3` 度を表します。
 *
 * @return 生のセンサー値。エラー時は負の値。
 */
int sensor_read_raw(void);

/**
 * @brief 指定チャネルの温度センサー値を補正値つきで読み取ります。
 *
 * `offset` は 10 倍スケール済みの補正値を想定しています。
 * たとえば `5` を指定すると `0.5` 度分の補正です。
 *
 * @param channel 読み取り対象のセンサーチャネル。
 * @param offset 10 倍スケール済みの補正値。
 * @return 生のセンサー値。エラー時は負の値。
 */
int sensor_read_raw_with_offset(int channel, int offset);

#endif
