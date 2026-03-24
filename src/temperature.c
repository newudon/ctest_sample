#include "temperature.h"
#include "sensor.h"

/**
 * @brief 生のセンサー値を整数の摂氏温度へ変換します。
 *
 * 負の値はセンサーエラーとして扱い、`-1` を返します。
 *
 * @return 摂氏温度。センサーエラー時は `-1`。
 */
int temperature_read_celsius(void)
{
    int raw = sensor_read_raw();

    if (raw < 0) {
        return -1;
    }

    return raw / 10;
}

/**
 * @brief 指定チャネルの生値を整数の摂氏温度へ変換します。
 *
 * 負の値はセンサーエラーとして扱い、`-1` を返します。
 *
 * @param channel 読み取り対象のセンサーチャネル。
 * @param offset 10 倍スケール済みの補正値。
 * @return 摂氏温度。センサーエラー時は `-1`。
 */
int temperature_read_celsius_for_channel(int channel, int offset)
{
    int raw = sensor_read_raw_with_offset(channel, offset);

    if (raw < 0) {
        return -1;
    }

    return raw / 10;
}
