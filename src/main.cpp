#include <Arduino.h>
#include "volumeController.h"

// Pin assignments for buttons
const int buttonIncrease = 4; // Button to increase volume
const int buttonDecrease = 5; // Button to decrease volume
const int buttonMute = 6;     // Button to mute/unmute

// Variables to store the last state and debounce time for buttons
int lastButtonStateIncrease = HIGH;
int lastButtonStateDecrease = HIGH;
int lastButtonStateMute = HIGH;

unsigned long lastDebounceTimeIncrease = 0;
unsigned long lastDebounceTimeDecrease = 0;
unsigned long lastDebounceTimeMute = 0;

void setup() {
  initializePins(); // Initialize pin modes for buttons, LEDs, and potentiometer
  Serial.begin(9600);
  Serial.println("System Initialized");
  Serial.print("Current Volume: ");
  Serial.println(100); // Default volume level
}

void loop() {
  if (debounceButton(buttonIncrease, lastButtonStateIncrease, lastDebounceTimeIncrease)) {
    volumeIncrease(); // Handle volume increase
    flashLED(ledIncrease); // Flash increase LED
  } else if (debounceButton(buttonDecrease, lastButtonStateDecrease, lastDebounceTimeDecrease)) {
    volumeDecrease(); // Handle volume decrease
    flashLED(ledDecrease); // Flash decrease LED
  } else if (debounceButton(buttonMute, lastButtonStateMute, lastDebounceTimeMute)) {
    toggleMute(); // Toggle mute
  }

  // Check for IR remote input
  handleIRInput();
}
