# ESP32 Integration Guide

To serve this beautiful dashboard from your ESP32, you have a few options. The easiest way is to use **SPIFFS / LittleFS** to store the files (`index.html`, `style.css`, `script.js`) in the ESP32's flash memory.

## 1. Uploading Files to ESP32
1. Create a folder named `data` in your Arduino sketch directory.
2. Place `index.html`, `style.css`, and `script.js` inside this `data` folder.
3. Use the **ESP32 Sketch Data Upload** tool in the Arduino IDE to upload the files to the ESP32's SPIFFS.

## 2. Arduino Code Structure (ESPAsyncWebServer Example)

In your ESP32 code, you should include the `ESPAsyncWebServer` library.

### Serving the Web Pages
```cpp
#include <SPIFFS.h>
#include <ESPAsyncWebServer.h>

AsyncWebServer server(80);

void setup() {
  // Initialize SPIFFS
  if(!SPIFFS.begin(true)){
    Serial.println("An Error has occurred while mounting SPIFFS");
    return;
  }

  // Serve the HTML, CSS and JS
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index.html", "text/html");
  });
  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/style.css", "text/css");
  });
  server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/script.js", "text/javascript");
  });
}
```

### Implementing the API Endpoints

The javascript dashboard expects two endpoints to get real-time state and to handle reservations:

* **`GET /status`**: Returns the JSON state of the parking slots.
```cpp
  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request){
    String json = "{";
    // Build JSON based on your hardware state
    // Example: "1": {"status": "Occupied", "gate": "Closed"}, "2": {"status": "Free", "gate": "Open"}
    json += "\"1\": {\"status\":\"" + slot1Status + "\", \"gate\":\"" + slot1Gate + "\"},";
    json += "\"2\": {\"status\":\"" + slot2Status + "\", \"gate\":\"" + slot2Gate + "\"},";
    json += "\"3\": {\"status\":\"" + slot3Status + "\", \"gate\":\"" + slot3Gate + "\"}";
    json += "}";
    
    // Allow CORS if testing from a local computer
    AsyncWebServerResponse *response = request->beginResponse(200, "application/json", json);
    response->addHeader("Access-Control-Allow-Origin", "*");
    request->send(response);
  });
```

* **`POST /reserve`**: Takes a parameter `?slot=ID`.
```cpp
  server.on("/reserve", HTTP_POST, [](AsyncWebServerRequest *request){
    if(request->hasParam("slot")){
      String slotId = request->getParam("slot")->value();
      
      // Hardware Action: Open servo gate for this slot, turn on Yellow LED
      if (slotId == "1") {
          // Open servo 1, turn on yellow LED
      }
      
      String jsonResponse = "{\"success\": true}";
      AsyncWebServerResponse *response = request->beginResponse(200, "application/json", jsonResponse);
      response->addHeader("Access-Control-Allow-Origin", "*");
      request->send(response);
    } else {
      request->send(400, "text/plain", "Missing slot ID");
    }
  });
```

## Testing Locally without ESP32
The `script.js` has a built-in **Demo Mode**. If you just double click the `index.html` file on your computer, the javascript will automatically simulate the network requests. When you click "Reserve", you will see the gate visually "open" and the slot turn to "Occupied" after 5 seconds!
