#ifndef TEMPERATURE_H
#define TEMPERATURE_H

/**
 * @brief 現在の温度を摂氏で取得します。
 *
 * `sensor_read_raw()` から生のセンサー値を取得し、10 で割って
 * 摂氏温度へ変換します。
 *
 * @return 変換後の摂氏温度。センサーがエラーを返した場合は `-1`。
 */
int temperature_read_celsius(void);

/**
 * @brief 指定チャネルの温度を補正値込みで摂氏へ変換します。
 *
 * `sensor_read_raw_with_offset(channel, offset)` の結果を 10 で割って
 * 摂氏温度へ変換します。
 *
 * @param channel 読み取り対象のセンサーチャネル。
 * @param offset 10 倍スケール済みの補正値。
 * @return 変換後の摂氏温度。センサーがエラーを返した場合は `-1`。
 */
int temperature_read_celsius_for_channel(int channel, int offset);

#endif
