#include <Arduino_LSM9DS1.h>
#include <Servo.h>

Servo myservo;

float x, y, z;
int pos = 0;
int degreesX = 0;
int degreesY = 0;

void setup() {
  Serial.begin(9600);
  while (!Serial);
  myservo.attach(9);
  myservo.write(0);

  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }
}

void loop() {
  if (IMU.accelerationAvailable()) {
    IMU.readAcceleration(x, y, z);
  }
  if (y > 0.1) {
    pos += 1;
    if (pos == 180 || pos > 180) {
      pos = 180;
    }
    myservo.write(pos);
    y = 100 * y;
    degreesY = map(y, 0, 97, 0, 90);
    Serial.println(degreesY);
  } else if (y < -0.1) {
    pos -= 1;
    if (pos == 0) {
      pos = 0;
    }
    myservo.write(pos);
    y = 100 * y;
    degreesY = map(y, 0, -100, 0, 90);
    Serial.println(degreesY);
  }
  delay(4);
}
