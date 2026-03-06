# Smart Parking System: Hardware Integration & Setup Guide

This guide will walk you through the process of connecting all the hardware components for your IoT-based Smart Parking System and getting the whole system up and running.

---

## 1. Required Components

To build the complete system for 3 independent parking slots, you will need:
*   **1 x ESP32 Microcontroller** (The brain and web server)
*   **3 x IR Sensors** (To detect vehicle presence in each slot)
*   **3 x Servo Motors** (e.g., SG90 or MG996R, for the entry gates)
*   **3 x RGB/Traffic Light LED Modules** (Red, Yellow, Green indicators)
*   **1 x SPI OLED Display** (e.g., 0.96" SSD1306 SPI or similar)
*   **1 x External 5V Power Supply** (Crucial! Do not power 3 servos directly from the ESP32)
*   **Breadboard & Jumper Wires**

---

## 2. Wiring Connections

**IMPORTANT: Common Ground**
Ensure that the Ground (GND) of the ESP32, the external 5V power supply, and all sensors/modules are connected together!

### Powering the System
*   **ESP32:** Can be powered via USB or the VIN/5V pin from the power supply.
*   **External 5V Power Supply (+ and -):** Connect the positive (+) line to a designated power rail on your breadboard, and the negative (-) to the ground rail. Connect the ESP32's GND to this bottom rail.

### SPI OLED Display
*(Check your display's pinout, standard SPI connections are as follows)*
*   **VCC:** to ESP32 3.3V
*   **GND:** to Common Ground
*   **D0 / SCK (Clock):** to ESP32 GPIO 18
*   **D1 / MOSI (Data):** to ESP32 GPIO 23
*   **RES (Reset):** to ESP32 GPIO 4
*   **DC (Data/Command):** to ESP32 GPIO 2
*   **CS (Chip Select):** to ESP32 GPIO 5

### For Each Parking Slot (Multiply by 3)

**Slot 1:**
*   **IR Sensor 1:**
    *   VCC -> 3.3V or 5V
    *   GND -> Common Ground
    *   OUT (Signal) -> ESP32 GPIO 13
*   **Servo Motor 1 (Entry Gate):**
    *   VCC (Red) -> External 5V Rail
    *   GND (Brown/Black) -> Common Ground
    *   Signal (Yellow/Orange) -> ESP32 GPIO 12
*   **Traffic Light LED 1:**
    *   GND -> Common Ground
    *   Green LED -> ESP32 GPIO 14
    *   Yellow LED -> ESP32 GPIO 27
    *   Red LED -> ESP32 GPIO 26
*(Note: Use appropriate current-limiting resistors if your LEDs don't have them built-in, typically 220Ω - 330Ω).*

*Repeat this logic for Slot 2 and Slot 3, assigning them available GPIO pins on the ESP32 (e.g., 32, 33, 25 for LEDs, 15 for servo, 35 for IR, etc. - ensure you check an ESP32 pinout guide to avoid using strapping pins or input-only pins like 34-39 for outputs).*

---

## 3. The Logic Flow (How it works in the Code)

1.  **State 1: FREE**
    *   IR Sensor detects nothing.
    *   Green LED is ON (Red/Yellow OFF).
    *   Servo Gate is Closed.
    *   OLED displays +1 to Available slots.
    *   Website shows Free.
2.  **State 2: BOOKED**
    *   User clicks "Reserve" on the website.
    *   Website sends an HTTP POST request to the ESP32 (`/reserve?slot=1`).
    *   ESP32 turns OFF Green LED, turns ON Yellow LED.
    *   ESP32 signals the Servo motor to rotate to the Open position.
    *   OLED counts down the available slots.
3.  **State 3: OCCUPIED**
    *   The car arrives at the opened gate and enters.
    *   The IR Sensor detects the car.
    *   ESP32 waits a few seconds (so the car can fully pass), then closes the Servo Gate.
    *   ESP32 turns OFF Yellow, turns ON Red LED.
    *   Website updates status to Occupied.

---

## 4. Setting up the Code & Web Server

1.  Follow the instructions in the `esp32_integration_guide.md` I provided earlier.
2.  In the Arduino IDE, you will write a C++ program for the ESP32 that:
    *   Connects to your local Wi-Fi.
    *   Initializes the OLED display (using `Adafruit_SSD1306` library).
    *   Sets up the `ESPAsyncWebServer` to serve the HTML/CSS/JS files from the SPIFFS flash memory.
    *   Contains the `loop()` function to constantly read the 3 IR sensors. If an IR sensor goes LOW (object detected), it updates the local state variables and changes the LEDs/Servos to output the "Occupied" state.
    *   Has the API route `server.on("/reserve", ...)` to listen for incoming web bookings, change the state to `Booked`, and open the servo.

## 5. Running the System

1.  Power everything on. Ensure the external 5V supply is turned on before the ESP32 so the servos have power.
2.  Check the Serial Monitor in the Arduino IDE to get the IP Address of the ESP32.
3.  Open a web browser on your phone or computer (connected to the same Wi-Fi) and navigate to that IP address (e.g., `http://192.168.1.100`).
4.  The dashboard will load. 
5.  Click "Reserve" on standard slots to see the hardware servos and LEDs react in real-time!
