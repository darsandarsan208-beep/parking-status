# Hardware Assembly and Web Integration Guide

This step-by-step guide covers how to physically build your Smart Parking System and link it to the web dashboard we created.

---

## Part 1: Assembling the Hardware components

### Step 1: Power Distribution (Crucial First Step)
1. **Never power the servos from the ESP32.** The ESP32 cannot provide enough current for three motors. Doing so will cause the ESP32 to crash or reset.
2. Take your **External 5V Power Supply** (e.g., a 5V/2A or 5V/3A adapter). 
3. Connect the **Positive (+)** wire to the top red rail of your breadboard.
4. Connect the **Negative (-)** wire to the top blue/black rail (Ground rail) of your breadboard.
5. Take a jumper wire and connect a **GND pin on the ESP32** to the Ground rail on the breadboard. **This common ground is mandatory for the signals to work.**

### Step 2: Wiring the Servos (The Gates)
1. For **Servo 1**, plug its **Red** wire into the 5V power rail, and its **Brown/Black** wire into the Ground rail.
2. Plug the Servo 1 **Yellow/Orange (Signal)** wire into **ESP32 GPIO 12**.
3. Repeat for **Servo 2**, connecting its signal wire to **ESP32 GPIO 15**.
4. Repeat for **Servo 3**, connecting its signal wire to **ESP32 GPIO 16**.

### Step 3: Wiring the IR Sensors (Vehicle Detection)
1. Provide 3.3V or 5V to the VCC pins of all three IR sensors (use the ESP32's 3.3V pin or the external 5V rail).
2. Connect the GND pins of all three IR sensors to the breadboard Ground rail.
3. Connect **IR Sensor 1 OUT** to **ESP32 GPIO 13**.
4. Connect **IR Sensor 2 OUT** to **ESP32 GPIO 35**.
5. Connect **IR Sensor 3 OUT** to **ESP32 GPIO 34**.

### Step 4: Wiring the LED Modules (Visual Indicators)
*Note: If using raw LEDs, put a 220-ohm resistor inline with the positive leg.*
1. Connect the GND pins of the LED modules to the Ground rail.
2. **Slot 1 LEDs:** Connect Green to **GPIO 14**, Yellow to **GPIO 27**, Red to **GPIO 26**.
3. **Slot 2 LEDs:** Connect Green to **GPIO 25**, Yellow to **GPIO 33**, Red to **GPIO 32**.
4. **Slot 3 LEDs:** Connect Green to **GPIO 4**, Yellow to **GPIO 2**, Red to **GPIO 0** (Or any other available outputs).

---

## Part 2: Preparing the ESP32 Code

To link the physical hardware to the beautiful UI we just made, we need to upload a C++ program to the ESP32. I have created a full **`Arduino_Smart_Parking.ino`** program for you to upload.

### Step 1: Install the ESP32 Arduino Core
1. Open the Arduino IDE. 
2. Go to **File -> Preferences**.
3. In "Additional Boards Manager URLs", paste: `https://dl.espressif.com/dl/package_esp32_index.json`
4. Go to **Tools -> Board -> Boards Manager**, search for "esp32", and install it.

### Step 2: Install the Required Libraries
In the Arduino IDE go to **Sketch -> Include Library -> Manage Libraries** and install:
1.  **ESPAsyncWebServer** (By me-no-dev)
2.  **AsyncTCP** (By me-no-dev, required for ESP32)
3.  **ESP32Servo** (By Kevin Harrington)

### Step 3: Create the Complete .ino Code

*(I have generated a separate file named `Arduino_Smart_Parking.ino` containing the full C++ logic required to tie the sensors and the web server together. It handles the Wi-Fi connection, reading the sensors, moving the servos, updating the LEDs, and serving the website files.)*

---

## Part 4: Connecting the Web Pages to the ESP32

We must move the modern dashboard (`index.html`, `style.css`, and `script.js`) from your PC directly *into* the ESP32's memory so it can act as the web server.

1.  In your Arduino IDE, make sure your sketch is saved as `Arduino_Smart_Parking`.
2.  Go to the folder where that `.ino` file is saved, and create a new folder named `data` right next to it.
3.  Copy all three web files (`index.html`, `style.css`, `script.js`) and paste them inside that `data` folder.
4.  In the Arduino IDE, go to **Tools -> ESP32 Sketch Data Upload**. This takes the files in your `data` folder and flashes them into the SPIFFS memory of the ESP32. *(Note: you may need to install the LittleFS/SPIFFS upload plugin for your specific Arduino IDE version if it is not there).*

---

## Part 5: Running the Full System

1.  Turn on your external 5V power supply to give life to the servos and sensors.
2.  Plug the ESP32 into your computer. In the Arduino code, ensure you inserted your home **Wi-Fi SSID** and **Password** at the top of the file.
3.  Click the **Upload** button in the Arduino IDE to flash the `Arduino_Smart_Parking.ino` code.
4.  Once done, open the **Serial Monitor** at baud rate `115200`.
5.  Press the "EN" or "RST" button on the ESP32.
6.  The Serial Monitor will display: `Connecting to Wi-Fi... Connected! IP Address: 192.168.1.XX`
7.  **The Magic Moment:** Take out your smartphone, ensure it is on the same Wi-Fi network, open Safari or Chrome, and type in that precise IP address.

You will see the beautiful glassmorphism dashboard load instantly. Click "Reserve" on your phone, and the real physical servo motor next to you will open, and the yellow LED will turn on!
