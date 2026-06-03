// Analog microphone level test for ESP32.
// Use this if your microphone pins are: VCC, GND, OUT.
//
// Wiring:
//   Mic VCC -> ESP32 3V3
//   Mic GND -> ESP32 GND
//   Mic OUT -> ESP32 GPIO34
//
// Open Serial Monitor at 115200 baud.

const int MIC_PIN = 34;

void setup() {
  Serial.begin(115200);
  delay(500);
  analogReadResolution(12);
  Serial.println("Analog microphone level test ready.");
}

void loop() {
  const int samples = 200;
  long sum = 0;
  int minValue = 4095;
  int maxValue = 0;

  for (int i = 0; i < samples; i++) {
    int value = analogRead(MIC_PIN);
    sum += value;
    if (value < minValue) minValue = value;
    if (value > maxValue) maxValue = value;
    delayMicroseconds(250);
  }

  int average = sum / samples;
  int peakToPeak = maxValue - minValue;

  Serial.print("avg=");
  Serial.print(average);
  Serial.print(" min=");
  Serial.print(minValue);
  Serial.print(" max=");
  Serial.print(maxValue);
  Serial.print(" level=");
  Serial.println(peakToPeak);

  delay(100);
}
