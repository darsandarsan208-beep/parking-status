# User Access Guide: Smart Parking System

This guide explains how a driver (the user) will actually access and use the Smart Parking website on their phone or computer.

---

## 1. Connecting to the System

The ESP32 microcontroller acts as both the logic brain and the web server. There are two main ways to configure how users access it:

### Option A: Local Wi-Fi Network (Easiest & Most Common)
In this setup, the ESP32 connects to an existing Wi-Fi network (like a building's router or a smartphone hotspot).

1.  **Preparation:** The administrator programs the ESP32 with the SSID (name) and Password of the local Wi-Fi router.
2.  **Power On:** The Smart Parking System is turned on. It connects to the router and is assigned an IP address (e.g., `192.168.1.100`).
3.  **User Access:**
    *   The driver connects their smartphone to the **same local Wi-Fi network**.
    *   The driver opens their web browser (Chrome, Safari, etc.) and types the ESP32's IP address into the address bar: `http://192.168.1.100`.
    *   *Tip: To avoid users having to type an IP address, the network router can be configured or the ESP32 can use mDNS (Multicast DNS) so users can type something friendly like `http://parking.local`.*

### Option B: ESP32 Access Point (AP) Mode (Stand-alone)
In this setup, the ESP32 creates its own dedicated Wi-Fi network. This is great for open parking lots with no existing Wi-Fi infrastructure.

1.  **Preparation:** The ESP32 is programmed in "AP Mode" to broadcast its own Wi-Fi network, let's call it "Smart_Parking_Free_WiFi".
2.  **Power On:** The system turns on and starts broadcasting the network.
3.  **User Access:**
    *   The driver arrives at the parking lot.
    *   They open their phone's Wi-Fi settings and look for the network named **"Smart_Parking_Free_WiFi"**.
    *   Once connected, they open their browser and go to the ESP32's default gateway address (usually `http://192.168.4.1`).
    *   *Tip: Using a "Captive Portal" library on the ESP32 can automatically pop up the dashboard on the user's phone the moment they connect to the Wi-Fi!*

---

## 2. The User Experience (Step-by-Step)

Once the dashboard loads on their screen, here is what the user experiences:

### Step 1: Viewing Availability
*   The driver immediately sees a large, modern summary at the top showing the total available slots (e.g., "Available Slots: 2/3").
*   They see a visual grid representing the physical parking spaces.
*   Each space clearly indicates its status:
    *   🟢 **Green / "Free"**: Empty and available. The "Reserve" button is active.
    *   🔴 **Red / "Occupied"**: A physical car is currently parked there. The button is grayed out and says "Not Available".
    *   🟡 **Yellow / "Booked"**: Someone else just reserved this slot. The button says "Reserved".

### Step 2: Making a Reservation
*   The driver taps the **"Reserve"** button on an available slot (e.g., Slot 1).
*   **Instant Feedback:** The UI immediately changes the slot to Yellow ("Booked") and shows the gate status changing to "Opening...".
*   **Hardware Reaction:** In the real world, the Yellow LED for Slot 1 turns on, and the servo motor gate opens to let them in. The physical OLED display at the entrance updates the total free slot count.

### Step 3: Parking the Car
*   The driver drives towards Slot 1. The gate is open for them.
*   Once their car enters the spot, the IR sensor detects the vehicle.
*   **Hardware Reaction:** The ESP32 automatically closes the servo gate behind them, turns off the Yellow LED, and turns on the Red LED.
*   **Website Update:** If anyone (including the driver) is looking at the dashboard, Slot 1 will automatically change from Yellow ("Booked") to Red ("Occupied").

### Step 4: Leaving (Optional Automatic Reset)
*   When the driver is ready to leave, they simply drive out.
*   The IR sensor detects that the car is gone.
*   The system automatically resets the slot back to Green ("Free") on both the physical LEDs and the website, ready for the next user.
