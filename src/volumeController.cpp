#include <Arduino.h>
#include <IRremote.h>
#include "volumeController.h"

// Pin assignments
const int ledDecrease = 2; // LED to indicate volume decrease
const int ledIncrease = 3; // LED to indicate volume increase
const int irReceiverPin = 10; // Pin for the IR receiver


// DS1804 digital potentiometer pin assignments
const int inc = 7; // Increment pin for the digital potentiometer
const int ud = 8;  // Up/Down pin to control direction (volume increase/decrease)
const int cs = 9;  // Chip Select pin to enable the potentiometer

// Volume and mute control variables
bool isMuted = false; // Tracks whether the system is muted
int currentVolume = 100; // Current volume level (0 to 100)
int previousVolume = 100; // Stores the last volume level before muting
const int volumeStep = 10; // Volume adjustment step (in percentage)

// IR remote codes (specific to the remote control being used)
const unsigned long VOL_UP_CODE = 0xF7084E87;   // Code for volume up
const unsigned long VOL_DOWN_CODE = 0xFB044E87; // Code for volume down
const unsigned long MUTE_CODE = 0xD6294E87;     // Code for mute/unmute

// Function to initialize pin modes and set initial states
void initializePins() {
  // Configure digital potentiometer pins
  pinMode(cs, OUTPUT);
  pinMode(inc, OUTPUT);
  pinMode(ud, OUTPUT);

  // Set initial states for potentiometer pins
  digitalWrite(cs, HIGH); // Chip Select is high (inactive)
  digitalWrite(inc, HIGH); // Increment pin high
  digitalWrite(ud, LOW);   // Set direction to decrease by default

  // Configure LED pins
  pinMode(ledIncrease, OUTPUT);
  pinMode(ledDecrease, OUTPUT);

  // Turn LEDs off initially
  digitalWrite(ledIncrease, LOW);
  digitalWrite(ledDecrease, LOW);

  // Initialize IR receiver
  IrReceiver.begin(irReceiverPin);
}

// Function to debounce button inputs (not used in current code)
bool debounceButton(int buttonPin, int &lastButtonState, unsigned long &lastDebounceTime) {
  int buttonState = digitalRead(buttonPin);
  unsigned long currentTime = millis();

  // Check if button state has changed and debounce delay has passed
  if (buttonState == LOW && lastButtonState == HIGH && currentTime - lastDebounceTime > debounceDelay) {
    lastDebounceTime = currentTime;
    lastButtonState = buttonState;
    return true;
  }
  lastButtonState = buttonState;
  return false;
}

// Function to increase the volume
void volumeIncrease() {
  // Check if not muted and volume is below the maximum
  if (!isMuted && currentVolume < 100) {
    adjustVolume(true, volumeStep); // Increase volume on potentiometer
    currentVolume += volumeStep; // Update current volume
    Serial.print("Volume Increased: ");
    Serial.println(currentVolume);
  } else {
    Serial.println("Volume at maximum or muted.");
  }
}

// Function to decrease the volume
void volumeDecrease() {
  // Check if not muted and volume is above the minimum
  if (!isMuted && currentVolume >= volumeStep) {
    adjustVolume(false, volumeStep); // Decrease volume on potentiometer
    currentVolume -= volumeStep; // Update current volume
    Serial.print("Volume Decreased: ");
    Serial.println(currentVolume);
  } else {
    Serial.println("Volume at minimum or muted.");
  }
}

// Function to toggle mute state
void toggleMute() {
  isMuted = !isMuted; // Toggle mute state
  if (isMuted) {
    previousVolume = currentVolume; // Save current volume before muting
    adjustVolume(false, currentVolume / 10); // Reduce volume to 0
    currentVolume = 0; // Set current volume to 0
    Serial.println("Muted");
  } else {
    adjustVolume(true, previousVolume / 10); // Restore previous volume
    currentVolume = previousVolume; // Set current volume to previous level
    Serial.print("Unmuted. Volume Restored: ");
    Serial.println(currentVolume);
  }
}

// Function to handle input from the IR remote
void handleIRInput() {
  // Check if an IR signal has been received
  if (IrReceiver.decode()) {
    unsigned long irCode = IrReceiver.decodedIRData.decodedRawData; // Get the received IR code

    // Use switch-case to handle the received code
    switch (irCode) {
      case MUTE_CODE:
        toggleMute(); // Mute or unmute
        break;
      case VOL_UP_CODE:
        volumeIncrease(); // Increase volume
        flashLED(ledIncrease); // Flash the increase LED
        break;
      case VOL_DOWN_CODE:
        volumeDecrease(); // Decrease volume
        flashLED(ledDecrease); // Flash the decrease LED
        break;
      default:
        // Optionally handle unexpected irCode values
        break;
    }

    IrReceiver.resume(); // Resume receiving IR signals
  }
}

// Function to adjust the volume on the digital potentiometer
void adjustVolume(bool increase, int steps) {
  digitalWrite(cs, LOW); // Enable the potentiometer
  digitalWrite(ud, increase ? HIGH : LOW); // Set direction

  // Perform the specified number of steps
  for (int i = 0; i < steps; i++) {
    digitalWrite(inc, LOW); // Trigger increment
    delay(1);
    digitalWrite(inc, HIGH); // Reset increment
    delay(1);
  }

  digitalWrite(cs, HIGH); // Disable the potentiometer
}

// Function to flash an LED for feedback
void flashLED(int ledPin) {
  digitalWrite(ledPin, HIGH); // Turn LED on
  delay(100); // Wait 100ms
  digitalWrite(ledPin, LOW); // Turn LED off
}
