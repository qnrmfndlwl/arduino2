#include <Servo.h>
#define PIN_IR A0
#define PIN_LED 9
#define PIN_SERVO 10
#define _DUTY_MIN 1000
#define _DUTY_NEU 1500
#define _DUTY_MAX 2000
#define _DIST_MIN 100.0f
#define _DIST_MAX 250.0f
#define EMA_ALPHA 0.12
#define LOOP_INTERVAL 75



Servo myservo;
unsigned long last_loop_time;
float dist_prev = _DIST_MIN;
float dist_ema = _DIST_MIN;

void setup() {
  pinMode(PIN_LED, OUTPUT);
  myservo.attach(PIN_SERVO);
  myservo.writeMicroseconds(_DUTY_NEU);
  Serial.begin(1000000);
}

void loop() {
  unsigned long now = millis();
  if (now < last_loop_time + LOOP_INTERVAL) return;
  last_loop_time += LOOP_INTERVAL;

  int a_value = analogRead(PIN_IR);
  float dist_raw = (6762.0f / (a_value - 9.0f) - 4.0f) * 10.0f - 60.0f;

  float dist_filtered;
  if (isnan(dist_raw) || dist_raw <= 0.0f || dist_raw < _DIST_MIN || dist_raw > _DIST_MAX) {
    dist_filtered = dist_prev;
  } else {
    dist_filtered = dist_raw;
    dist_prev = dist_raw;
  }

  dist_ema = EMA_ALPHA * dist_filtered + (1.0f - EMA_ALPHA) * dist_ema;

  if (dist_ema >= _DIST_MIN && dist_ema <= _DIST_MAX) {
    digitalWrite(PIN_LED, LOW);
  } else {
    digitalWrite(PIN_LED, HIGH);
  }

  float t = (dist_ema - _DIST_MIN) / (_DIST_MAX - _DIST_MIN);
  if (t < 0.0f) t = 0.0f;
  if (t > 1.0f) t = 1.0f;
  int angle = (int)(t * 180.0f + 0.5f);
  myservo.write(angle);

  Serial.print("IR:"); Serial.print(a_value);
  Serial.print(",dist_raw:"); Serial.print(dist_raw);
  Serial.print(",ema:"); Serial.print(dist_ema);
  Serial.print(",angle:"); Serial.println(angle);
}
  
