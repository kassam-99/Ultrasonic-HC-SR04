/*
 * Ultrasonic_Advanced_ESP32
 *
 * Purpose: HC-SR04 distance readout with compact one-line statistics
 *          (count/min/max/avg) every 10 valid readings.
 * Board:   ESP32 dev module
 * Wiring:  VCC -> 5V (VIN), GND -> GND, TRIG -> GPIO 18, ECHO -> GPIO 19
 * Serial:  115200 baud
 *
 * WARNING: The HC-SR04 ECHO output is 5V, but ESP32 GPIOs are 3.3V and
 *          NOT 5V-tolerant. Use a voltage divider (e.g. 1k / 2k) on ECHO,
 *          or a 3.3V-compatible module such as the HC-SR04P / RCWL-1601.
 *          TRIG is safe: the sensor accepts a 3.3V trigger pulse.
 */

// ESP32 HC-SR04 Ultrasonic Sensor Code with Compact Output

#define TRIG_PIN 18  // ESP32 GPIO for TRIG
#define ECHO_PIN 19  // ESP32 GPIO for ECHO (through voltage divider!)

#define PULSE_TIMEOUT_US 30000UL  // Echo timeout: ~30 ms covers max range (~500 cm)
#define MAX_RANGE_CM 400          // HC-SR04 rated max range
#define READ_INTERVAL_MS 500      // Delay between readings (>60 ms avoids echo overlap)
#define STATS_EVERY 10            // Print statistics every N valid readings

// Statistics variables
float minDistance = 9999;
float maxDistance = 0;
float totalDistance = 0;
unsigned long readingCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println(F("=== ESP32 Ultrasonic Sensor Test ==="));
  Serial.println(F("TRIG -> GPIO 18 | ECHO -> GPIO 19 | Power -> 5V | GND -> GND"));
  Serial.println();
  delay(1000);
}

void loop() {
  float distance = getDistance();

  if (distance > 0 && distance < MAX_RANGE_CM) {
    // Update statistics
    if (distance < minDistance) minDistance = distance;
    if (distance > maxDistance) maxDistance = distance;
    totalDistance += distance;
    readingCount++;

    // Print reading and stats in one line every 10 readings
    if (readingCount % STATS_EVERY == 0) {
      float average = totalDistance / readingCount;
      Serial.printf("Distance: %.2f cm | Stats -> Count: %lu | Min: %.2f cm | Max: %.2f cm | Avg: %.2f cm\n",
                    distance, readingCount, minDistance, maxDistance, average);
    } else {
      Serial.printf("Distance: %.2f cm\n", distance);
    }
  } else {
    Serial.println("Warning: Out of range or no signal!");
  }

  delay(READ_INTERVAL_MS);
}

// Function to get distance from HC-SR04 sensor (-1 = timeout / no echo)
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, PULSE_TIMEOUT_US); // timeout 30ms

  if (duration == 0) return -1; // no echo
  return duration * 0.0343 / 2.0; // speed of sound formula
}
