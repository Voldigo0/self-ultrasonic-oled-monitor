#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Initialize the SH1106 OLED display (SDA = GPIO 21, SCL = GPIO 22)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// Define Ultrasonic Sensor Pins
const int trigPin = 5;  // GPIO 5
const int echoPin = 18; // GPIO 18

// Define Passive Buzzer Pin
const int buzzerPin = 19; // GPIO 19

long duration;
float distanceCm;

void setup() {
  Serial.begin(115200);

  // Initialize I2C Communication
  Wire.begin(21, 22);
  
  // Start the display
  u8g2.begin();
  u8g2.setI2CAddress(0x3C * 2);

  // Set Pin Modes
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT);  
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // Clear the trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Send 10-microsecond pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo pin
  duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout

  // Calculate distance in centimeters
  distanceCm = (duration * 0.0343) / 2;

  // Debugging output to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  // --- Passive Buzzer Logic (Proximity Alert) ---
  if (distanceCm > 0 && distanceCm <= 50) {
    // Pitch gets higher (1000Hz to 2500Hz) as distance gets smaller
    int toneFreq = map((int)distanceCm, 2, 50, 2500, 1000);
    
    // Beep duration gets shorter as distance gets smaller
    int beepDuration = map((int)distanceCm, 2, 50, 30, 200);

    tone(buzzerPin, toneFreq, beepDuration);
  } else {
    // Silence buzzer if object is far or out of range
    noTone(buzzerPin);
  }

  // --- Draw on OLED Display ---
  u8g2.clearBuffer();          

  // Title text layout
  u8g2.setFont(u8g2_font_ncenB08_tr); 
  u8g2.drawStr(10, 15, "ESP32 RANGEFINDER");  
  u8g2.drawHLine(0, 20, 128); // Aesthetic divider line

  // Format and print the distance reading
  if (distanceCm <= 0 || distanceCm > 400) {
    // Out of range check
    u8g2.setFont(u8g2_font_logisoso20_tf);
    u8g2.drawStr(15, 52, "Out of Range");
  } else {
    // Normal reading
    u8g2.setFont(u8g2_font_logisoso22_tf); 
    
    // Convert float to string
    char distString[10];
    dtostrf(distanceCm, 4, 1, distString); 
    
    u8g2.drawStr(10, 54, distString);
    u8g2.drawStr(85, 54, "cm");
  }

  u8g2.sendBuffer(); // Push changes to display
  
  delay(100); // Small delay for screen updates
}