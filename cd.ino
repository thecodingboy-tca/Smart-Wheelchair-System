/*
  SMART WHEELCHAIR SAFETY ASSISTANT
  4 HC-SR04 Ultrasonic Sensors
  Arduino UNO
*/

// Ultrasonic sensor pins
const int trigPins[4] = {2, 4, 7, 9};
const int echoPins[4] = {3, 5, 8, 10};

// Output pins
const int buzzerPin = 6;
const int redLED = 11;
const int greenLED = 12;

// Sensor names
const char* sensorNames[4] = {
  "FRONT", "LEFT", "RIGHT", "REAR"
};

float distances[4];
float nearestDistance = 999;
int nearestSensor = -1;

// Buzzer control
bool buzzerOn = false;
unsigned long lastToggle = 0;

void setup() {

  Serial.begin(9600);

  for (int i = 0; i < 4; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
    digitalWrite(trigPins[i], LOW);
  }

  pinMode(buzzerPin, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(greenLED, HIGH);

  Serial.println("SMART WHEELCHAIR SAFETY SYSTEM");
}

float getDistance(int sensor) {

  digitalWrite(trigPins[sensor], LOW);
  delayMicroseconds(2);

  digitalWrite(trigPins[sensor], HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPins[sensor], LOW);

  long duration = pulseIn(
    echoPins[sensor], HIGH, 25000UL
  );

  if (duration == 0) {
    return 999;
  }

  return duration * 0.0343 / 2;
}

void loop() {

  nearestDistance = 999;
  nearestSensor = -1;

  // Read all four sensors one by one
  for (int i = 0; i < 4; i++) {

    distances[i] = getDistance(i);

    Serial.print(sensorNames[i]);
    Serial.print(": ");

    if (distances[i] == 999) {
      Serial.println("No echo");
    } else {
      Serial.print(distances[i]);
      Serial.println(" cm");

      if (distances[i] < nearestDistance) {
        nearestDistance = distances[i];
        nearestSensor = i;
      }
    }

    // Reduce ultrasonic interference
    delay(60);
  }

  Serial.println("----------------------");

  // Display nearest obstacle
  if (nearestSensor >= 0) {
    Serial.print("Nearest obstacle: ");
    Serial.println(sensorNames[nearestSensor]);

    Serial.print("Nearest distance: ");
    Serial.println(nearestDistance);
  }

  // SAFE ZONE
  if (nearestDistance > 100) {

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzerPin, LOW);

    buzzerOn = false;
    lastToggle = millis();

  }

  // WARNING ZONE
  else if (nearestDistance > 50) {

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzerPin, LOW);

    buzzerOn = false;
    lastToggle = millis();

  }

  // DANGER ZONE
  else {

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

    int beepInterval;

    if (nearestDistance <= 20) {
      beepInterval = 150;
    }
    else if (nearestDistance <= 35) {
      beepInterval = 300;
    }
    else {
      beepInterval = 600;
    }

    // Non-blocking buzzer control
    unsigned long currentTime = millis();

    unsigned long waitTime =
      buzzerOn ? 80 : beepInterval - 80;

    if (currentTime - lastToggle >= waitTime) {

      buzzerOn = !buzzerOn;

      digitalWrite(
        buzzerPin,
        buzzerOn ? HIGH : LOW
      );

      lastToggle = currentTime;
    }
  }

  Serial.println();
}
