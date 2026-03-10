/*
  ===============================================
  LINE FOLLOWING ROBOT – FINAL VERSION (STABLE)
  -----------------------------------------------
  Simulation Environment: Proteus 8 Professional
  Microcontroller: Arduino Uno (ATmega328P)
  Motor Driver: L293D
  Sensors: IR Obstacle Sensors (Left and Right)
  -----------------------------------------------
  Author: [MOSUDI EMMANUEL]
  Department of Mechatronics Engineering
  Project: Line Following Robot (ICT 215)
  ===============================================
*/

// Motor driver connections
const int IN1 = 2;   // Left Motor - Forward
const int IN2 = 3;   // Left Motor - Reverse
const int IN3 = 8;   // Right Motor - Forward
const int IN4 = 9;   // Right Motor - Reverse

// Infrared sensor inputs
const int leftSensor = 6;   
const int rightSensor = 7;  

void setup() {
  // Motor control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sensor pins as inputs
  pinMode(leftSensor, INPUT);
  pinMode(rightSensor, INPUT);

  // Optional: Start Serial Monitor (for debugging)
  Serial.begin(9600);
  Serial.println("Line Follower Robot Initialized...");
}

void loop() {
  // Read sensor states
  bool leftDetect = digitalRead(leftSensor);
  bool rightDetect = digitalRead(rightSensor);

  // Print sensor status for observation
  Serial.print("Left Sensor: ");
  Serial.print(leftDetect);
  Serial.print(" | Right Sensor: ");
  Serial.println(rightDetect);

  // In Proteus IR modules:
  // HIGH = White Surface (Reflective)
  // LOW  = Black Line (Absorbs IR)
  
  if (leftDetect == HIGH && rightDetect == HIGH) {
    // Move Forward
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
    Serial.println("Moving Forward...");
  } 
  else if (leftDetect == LOW && rightDetect == HIGH) {
    // Turn Left (left sensor sees black line)
    digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
    Serial.println("Turning Left...");
  } 
  else if (leftDetect == HIGH && rightDetect == LOW) {
    // Turn Right (right sensor sees black line)
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
    Serial.println("Turning Right...");
  } 
  else {
    // Stop (both sensors on black line or off track)
    digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
    Serial.println("Stopped or Off Track...");
  }

  // Small delay for stability (helps in both simulation and hardware)
  delay(10);
}
