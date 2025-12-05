/*********************************************************************
 * DF Pong Controller
 * 
 * This program implements a Bluetooth Low Energy controller for Pong.
 * It sends movement data to a central device running in the browser and
 * provides audio feedback through a buzzer.
 *
 * Game Link : https://digitalfuturesocadu.github.io/df-pong/
 * 
 * Movement Values:
 * 0 = No movement / Neutral position
 * 1 = UP movement (paddle moves up)
 * 2 = DOWN movement (paddle moves down)
 * 3 = Handshake signal (used for initial connection verification)
 * 
 * Key Functions:
 * - handleInput(): Process the inputs to generate the states
 * - sendMovement(): Sends movement data over BLE (0-3)
 * - updateBLE(): Handles BLE connection management and updates
 * - updateBuzzer(): Provides different buzzer patterns for different movements
 * 
 * Key Variables:
 * - currentMovement: Stores current movement state (0-2)
 * - deviceName : GIVE YOUR DEVICE AN APPROPRIATE NAME
 * - LED_PIN : It is important to see the status of the arduino through the LED. 
      if you can see the built-in add an external one and update the pin it is connected to
 * 

 *********************************************************************/



#include <ArduinoBLE.h>
#include "ble_functions.h"
#include "buzzer_functions.h"
#include <Arduino_LSM6DS3.h> 

const int DEVICE_NUMBER = 8;
const int PRESSURE_PIN = A0;

String deviceNameStr = "DFPONG-" + String(DEVICE_NUMBER);
const char* deviceName = deviceNameStr.c_str();

const int BUZZER_PIN = 11;
const int LED_PIN = LED_BUILTIN;

int currentMovement = 0;

void setup() 
{
  Serial.begin(9600);
  delay(1000);

  Serial.println("=== DF Pong Controller Starting ===");

  pinMode(LED_PIN, OUTPUT);

  setupBLE(deviceName, DEVICE_NUMBER, LED_PIN);
  setupBuzzer(BUZZER_PIN);

  // ========================================================
  // accelelator set up
  // ========================================================
  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }
  Serial.println("IMU initialized.");
}

void loop() 
{
  updateBLE();
  handleInput();
  sendMovement(currentMovement);
  updateBuzzer(currentMovement);
}

void handleInput() 
{
  int pressureValue = analogRead(PRESSURE_PIN);   // 0–1023
  Serial.println(pressureValue);

  // ---- Choose thresholds ----
 //if (pressureValue > 260) {
 // currentMovement = 1;   // UP
///}
///else if (pressureValue < 240) {
////  currentMovement = 2;   // DOWN
//}
//else {
 //// currentMovement = 0;   // STOP
//}   // LOW pressure = move DOWN



  // --- LED feedback --- //notowkring
  if (currentMovement == 1) {
    digitalWrite(LED_PIN, HIGH);   // LED ON
  } else {
    digitalWrite(LED_PIN, LOW);    // LED OFF
  }
//}

  float ax, ay, az;
  IMU.readAcceleration(ax, ay, az);

  //  if you sweep fast enough that is your priority ----
  if (ax> 0.05) {
    currentMovement = 1;   // UP movement
  }
  else if (ax < -0.05) {
    currentMovement = 2;   // DOWN movement
  }
  else {
   //oh wait you forgot to sweep check out the tie//
    if (pressureValue > 260) {
      currentMovement = 1; // up movement
    }
    else if (pressureValue < 240) {
      currentMovement = 2; //down movement
    }
    else {
      currentMovement = 0;
    }
  }
}

