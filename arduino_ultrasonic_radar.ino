#include <Servo.h>

namespace {
constexpr byte TRIG_PIN = 10;
constexpr byte ECHO_PIN = 8;
constexpr byte SERVO_PIN = 9;
constexpr byte LED_PIN = 11;

constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;
constexpr float SOUND_SPEED_CM_PER_US = 0.0343f;
constexpr float ALERT_DISTANCE_CM = 100.0f;

Servo scanner;

float measureDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return -1.0f;  // No echo received before the timeout.
  }

  return (duration * SOUND_SPEED_CM_PER_US) / 2.0f;
}

void scanAtAngle(int angleDegrees) {
  scanner.write(angleDegrees);
  delay(30);  // Allow the servo to approach the requested position.

  const float distanceCm = measureDistanceCm();
  const bool objectInRange =
      distanceCm >= 0.0f && distanceCm <= ALERT_DISTANCE_CM;

  digitalWrite(LED_PIN, objectInRange ? HIGH : LOW);

  Serial.print(F("Angle: "));
  Serial.print(angleDegrees);
  Serial.print(F(" deg | Distance: "));

  if (distanceCm < 0.0f) {
    Serial.println(F("No echo"));
  } else {
    Serial.print(distanceCm, 1);
    Serial.println(F(" cm"));
  }
}
}  // namespace

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  scanner.attach(SERVO_PIN);
  Serial.begin(9600);
  scanner.write(0);
  delay(500);
}

void loop() {
  for (int angle = 0; angle <= 180; ++angle) {
    scanAtAngle(angle);
  }

  for (int angle = 180; angle >= 0; --angle) {
    scanAtAngle(angle);
  }
}
