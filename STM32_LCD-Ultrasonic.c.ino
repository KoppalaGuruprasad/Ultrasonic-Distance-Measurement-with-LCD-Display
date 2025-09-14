#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin Definitions
#define TRIG_PIN PA0    // Trigger pin connected to PA0
#define ECHO_PIN PA1    // Echo pin connected to PA1
#define LED_PIN  D13    // Onboard LED pin D13

// Variables
float duration_us, distance_cm;
int distance;

// Initialize LCD (address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);      // Start Serial Monitor

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);  // Configure LED pin as output

  lcd.init();              // Initialize the LCD
  lcd.backlight();         // Turn on the backlight
}

void loop() {
  // Generate 10-microsecond pulse to TRIG pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure duration of pulse from ECHO pin
  duration_us = pulseIn(ECHO_PIN, HIGH);

  // Calculate distance in centimeters
  distance_cm = duration_us * 0.034 / 2;

  // Convert float to integer (truncates decimals)
  distance = (int)distance_cm;

  // Print distance to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Display distance on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance:");
  lcd.setCursor(0, 1);
  lcd.print(distance);
  lcd.print(" cm");

  // LED Control: Turn ON if distance < 15 cm
  if (distance < 15) {
    digitalWrite(LED_PIN, HIGH);  // Turn LED ON
  } else {
    digitalWrite(LED_PIN, LOW);   // Turn LED OFF
  }

  delay(500);  // Update every 0.5 seconds
}
