/*
 * Ultrasonic_Simple
 *
 * Purpose: Minimal HC-SR04 distance readout over Serial.
 * Board:   Arduino Uno (or any 5V AVR board)
 * Wiring:  VCC -> 5V, GND -> GND, TRIG -> A4, ECHO -> A5
 * Serial:  9600 baud
 */

// Define pins
#define TRIG_PIN A4
#define ECHO_PIN A5

// Echo timeout in microseconds (~30 ms covers the sensor's max range,
// and keeps loop() from blocking for up to 1 s when no echo returns)
#define PULSE_TIMEOUT_US 30000UL

#define READ_INTERVAL_MS 500  // Delay between readings (>60 ms avoids echo overlap)

void setup() {
  Serial.begin(9600);

  // Configure pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Ultrasonic Sensor Test Starting...");
}

void loop() {
  unsigned long duration;
  float distance;

  // Trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time (0 means timeout / no echo)
  duration = pulseIn(ECHO_PIN, HIGH, PULSE_TIMEOUT_US);

  if (duration == 0) {
    // No echo received - do not report it as 0 cm
    Serial.println("Out of range / no echo");
  } else {
    // Calculate distance in cm
    distance = duration * 0.0343 / 2;

    // Print results
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(READ_INTERVAL_MS); // Half-second delay between readings
}
