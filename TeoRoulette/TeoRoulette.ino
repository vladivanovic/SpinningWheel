#include <ESP32Servo.h>

const int buttonPin = 2; 
const int servoPin  = 3; 

Servo myServo;
bool isRunning = false;      
int lastButtonState = LOW;   

// --- CALIBRATION SETTING ---
// 1500 is the standard "stop" pulse. 
// If it creeps, try 1490, 1510, etc.
int stopPulse = 1500; 
int movePulse = 2300; // Full speed
// ---------------------------

void setup() {
  Serial.begin(9600);
  pinMode(buttonPin, INPUT_PULLDOWN);
  
  ESP32PWM::allocateTimer(0);
  myServo.setPeriodHertz(50);
  
  // Start in a detached (stopped) state
  Serial.println("System Ready. Motor is DETACHED (Hard Stop).");
}

void loop() {
  int currentButtonState = digitalRead(buttonPin);

  if (currentButtonState == HIGH && lastButtonState == LOW) {
    isRunning = !isRunning;
    
    if (isRunning) {
      Serial.println("Status: RUNNING");
      myServo.attach(servoPin); // Re-attach signal to move
      myServo.writeMicroseconds(movePulse); 
    } else {
      Serial.println("Status: STOPPED (Detached)");
      myServo.writeMicroseconds(stopPulse); // Send stop pulse first
      delay(50);                            // Give it a moment to react
      myServo.detach();                     // Kill the signal entirely
    }
    delay(200); // Debounce
  }
  lastButtonState = currentButtonState;
}