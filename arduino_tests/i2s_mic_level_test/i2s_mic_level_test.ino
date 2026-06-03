// I2S microphone level test for ESP32.
// Use this if your microphone pins are: VDD, GND, SCK, WS, SD, L/R.
//
// Wiring:
//   Mic VDD -> ESP32 3V3
//   Mic GND -> ESP32 GND
//   Mic SCK -> ESP32 GPIO14
//   Mic WS  -> ESP32 GPIO15
//   Mic SD  -> ESP32 GPIO32
//   Mic L/R -> ESP32 GND
//
// Open Serial Monitor at 115200 baud.

#include <driver/i2s.h>

const i2s_port_t I2S_PORT = I2S_NUM_0;

const int I2S_SCK = 14;
const int I2S_WS = 15;
const int I2S_SD = 32;

void setup() {
  Serial.begin(115200);
  delay(500);

  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_SD
  };

  i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_PORT, &pin_config);
  i2s_zero_dma_buffer(I2S_PORT);

  Serial.println("I2S microphone level test ready.");
}

void loop() {
  int32_t samples[256];
  size_t bytesRead = 0;

  esp_err_t result = i2s_read(I2S_PORT, samples, sizeof(samples), &bytesRead, 100 / portTICK_PERIOD_MS);
  if (result != ESP_OK || bytesRead == 0) {
    Serial.println("No I2S data.");
    delay(200);
    return;
  }

  int count = bytesRead / sizeof(int32_t);
  int32_t minValue = INT32_MAX;
  int32_t maxValue = INT32_MIN;
  long long sumAbs = 0;

  for (int i = 0; i < count; i++) {
    int32_t value = samples[i] >> 14;
    if (value < minValue) minValue = value;
    if (value > maxValue) maxValue = value;
    sumAbs += llabs(value);
  }

  long averageAbs = sumAbs / count;
  long peakToPeak = maxValue - minValue;

  Serial.print("avgAbs=");
  Serial.print(averageAbs);
  Serial.print(" peakToPeak=");
  Serial.println(peakToPeak);

  delay(100);
}
