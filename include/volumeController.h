#pragma once
// Pin assignments for LEDs
extern const int ledDecrease;
extern const int ledIncrease;
// Debounce delay 
const unsigned long debounceDelay = 50;
// Initializes pin modes for buttons, LEDs, and the digital potentiometer
void initializePins();
// Debounces a button input and returns true if a valid press is detected
bool debounceButton(int buttonPin, int &lastButtonState, unsigned long &lastDebounceTime);
// Handles volume increase functionality
void volumeIncrease();
// Handles volume decrease functionality
void volumeDecrease();
// Toggles mute/unmute functionality
void toggleMute();
// Handles input from the IR remote
void handleIRInput();
// Adjusts volume using the digital potentiometer
void adjustVolume(bool increase, int steps);
// Flashes an LED
void flashLED(int ledPin);
