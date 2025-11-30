/*
 * Wind Turbine Control Sketch
 * Controls an MG995 servo motor based on wind direction commands from Python
 * 
 * Connections:
 * - MG995 Signal Pin -> Arduino Pin 9
 * - MG995 VCC -> 5V (with external power supply recommended)
 * - MG995 GND -> GND
 * - USB -> Computer for serial communication
 */

#include <Servo.h>

#define SERVO_PIN 9
#define BAUD_RATE 9600
#define LED_PIN 13

Servo windTurbine;
int currentAngle = 90; // Starting position (center)
const int MIN_ANGLE = 0;
const int MAX_ANGLE = 180; // Standard servo range
const int SPEED = 10;     // Milliseconds between degree movements

void setup() {
  Serial.begin(BAUD_RATE);
  pinMode(LED_PIN, OUTPUT);
  
  // Flash LED to indicate startup
  digitalWrite(LED_PIN, HIGH);
  delay(100);
  digitalWrite(LED_PIN, LOW);
  delay(100);
  digitalWrite(LED_PIN, HIGH);
  delay(100);
  digitalWrite(LED_PIN, LOW);
  
  // Attach servo
  windTurbine.attach(SERVO_PIN);
  windTurbine.write(currentAngle);
  
  // Send initialization message
  delay(500);
  Serial.println("WIND_TURBINE_READY");
  Serial.flush();
}

void loop() {
  // Check for incoming serial commands
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim(); // Remove whitespace
    
    // Flash LED to indicate command received
    digitalWrite(LED_PIN, HIGH);
    
    processCommand(command);
    
    digitalWrite(LED_PIN, LOW);
  }
  
  delay(10); // Small delay to prevent overwhelming the loop
}

void processCommand(String command) {
  // Command format: "SET_ANGLE:XXX"
  if (command.startsWith("SET_ANGLE:")) {
    int colonIndex = command.indexOf(':');
    String angleStr = command.substring(colonIndex + 1);
    int targetAngle = angleStr.toInt();
    
    // Validate angle
    if (targetAngle >= MIN_ANGLE && targetAngle <= MAX_ANGLE) {
      moveServo(targetAngle);
      Serial.print("ANGLE_SET:");
      Serial.println(targetAngle);
      Serial.flush();
    } else {
      Serial.print("ERROR:INVALID_ANGLE:");
      Serial.println(targetAngle);
      Serial.flush();
    }
  }
  // Status request command
  else if (command.equals("GET_ANGLE")) {
    Serial.print("CURRENT_ANGLE:");
    Serial.println(currentAngle);
    Serial.flush();
  }
  // Test command
  else if (command.equals("TEST")) {
    Serial.println("TEST_OK");
    Serial.flush();
  }
  else if (command.length() > 0) {
    Serial.print("ERROR:UNKNOWN_COMMAND:");
    Serial.println(command);
    Serial.flush();
  }
}

// Move servo smoothly from current position to target angle
void moveServo(int targetAngle) {
  if (targetAngle > currentAngle) {
    // Move clockwise
    for (int angle = currentAngle; angle <= targetAngle; angle++) {
      windTurbine.write(angle);
      delay(SPEED);
    }
  } else if (targetAngle < currentAngle) {
    // Move counter-clockwise
    for (int angle = currentAngle; angle >= targetAngle; angle--) {
      windTurbine.write(angle);
      delay(SPEED);
    }
  }
  currentAngle = targetAngle;
}

