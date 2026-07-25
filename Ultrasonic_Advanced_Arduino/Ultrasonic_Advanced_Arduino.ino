/*
 * Ultrasonic_Advanced_Arduino
 *
 * Purpose: HC-SR04 distance readout with min/max/average statistics
 *          printed every 10 valid readings.
 * Board:   Arduino Uno (or any 5V AVR board)
 * Wiring:  VCC -> 5V, GND -> GND, TRIG -> A4, ECHO -> A5
 * Serial:  9600 baud
 */

// HC-SR04 connected to A4 (Trig) and A5 (Echo)

#define TRIG_PIN A4
#define ECHO_PIN A5

#define PULSE_TIMEOUT_US 30000UL  // Echo timeout: ~30 ms covers max range (~500 cm)
#define MAX_RANGE_CM 400          // HC-SR04 rated max range
#define READ_INTERVAL_MS 500      // Delay between readings (>60 ms avoids echo overlap)
#define STATS_EVERY 10            // Print statistics every N valid readings

// Statistics
float minDistance = 9999;
float maxDistance = 0;
float totalDistance = 0;
unsigned long readingCount = 0;   // unsigned long: int would overflow after 32767 readings

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println(F("=== Ultrasonic Sensor Full Test ==="));
  Serial.println(F("Pin Configuration:"));
  Serial.println(F("TRIG -> A4"));
  Serial.println(F("ECHO -> A5"));
  Serial.println(F("Power -> 5V"));
  Serial.println(F("GND -> GND"));
  Serial.println();
  delay(1000);
}

void loop() {
  float distance = getDistance();

  if (distance > 0 && distance < MAX_RANGE_CM) {  // HC-SR04 max range ~400 cm
    // Update stats
    if (distance < minDistance) minDistance = distance;
    if (distance > maxDistance) maxDistance = distance;
    totalDistance += distance;
    readingCount++;

    // Display current reading
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Display stats every 10 readings
    if (readingCount % STATS_EVERY == 0) {
      float average = totalDistance / readingCount;
      Serial.println("------ Statistics ------");
      Serial.print("Readings: "); Serial.println(readingCount);
      Serial.print("Min: "); Serial.print(minDistance); Serial.println(" cm");
      Serial.print("Max: "); Serial.print(maxDistance); Serial.println(" cm");
      Serial.print("Avg: "); Serial.print(average); Serial.println(" cm");
      Serial.println("------------------------");
    }
  } else {
    Serial.println("Warning: Out of range or no signal!");
  }

  delay(READ_INTERVAL_MS);
}

// Get distance from sensor (-1 = timeout / no echo)
float getDistance() {
  unsigned long duration;
  float distance;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, PULSE_TIMEOUT_US); // timeout after 30ms (max ~500cm)

  if (duration == 0) return -1; // Timeout

  distance = duration * 0.0343 / 2.0;
  return distance;
}
