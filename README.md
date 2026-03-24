# CTest sample

最小構成のサンプルです。`temperature_read_celsius()` は `sensor_read_raw()` に依存し、`temperature_read_celsius_for_channel()` は複数引数の `sensor_read_raw_with_offset()` に依存します。テストでは手書きの `mock_sensor` を使い、`ctest` から通常の C 実行ファイルとして実行します。

## Files

- `src/sensor.h`: モック対象の依存インターフェース
- `src/temperature.h`: テスト対象 API
- `src/temperature.c`: テスト対象実装
- `test/test_temperature.c`: CTest から実行する単純な C テスト
- `CMakeLists.txt`: CMake によるビルド定義
- `test/mock_sensor.[ch]`: このサンプル用の最小モック実装

## Mock example

複数引数の関数に対する期待値は、引数と戻り値をまとめて登録できます。

```c
sensor_read_raw_with_offset_ExpectAndReturn(2, 7, 318);
TEST_ASSERT_EQUAL_INT(31, temperature_read_celsius_for_channel(2, 7));
```

## Example

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
