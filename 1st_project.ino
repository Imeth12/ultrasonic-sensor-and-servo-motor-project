#include <Servo.h>      // Include servo motor library

Servo gateServo;        // Create servo object

// Ultrasonic sensor pins
const int trigPin = 8;
const int echoPin = 7;

// Variables to store distance calculation
long duration;
int distance;

void setup() {
  gateServo.attach(9);          // Connect servo signal pin to D9

  pinMode(trigPin, OUTPUT);     // Trig pin sends sound
  pinMode(echoPin, INPUT);      // Echo pin receives sound

  Serial.begin(9600);           // Start Serial Monitor
}

void loop() {

  // --- Send ultrasonic pulse ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // --- Read echo time ---
  duration = pulseIn(echoPin, HIGH);

  // --- Convert time to distance (cm) ---
  distance = duration * 0.034 / 2;

  // Print distance to Serial Monitor
  Serial.println(distance);

  // --- Gate control logic ---
  if (distance > 0 && distance < 15) {
    gateServo.write(90);     // Open gate
    delay(3000);             // Keep gate open for 3 seconds
    gateServo.write(0);      // Close gate
  } else {
    gateServo.write(0);      // Ensure gate stays closed
  }

  delay(200);                // Small delay for stability
}
