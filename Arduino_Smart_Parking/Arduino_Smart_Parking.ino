#include <WiFi.h>
#include <SPIFFS.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>

// --- USER CONFIGURATION ---
const char* ssid = "YOUR_WIFI_NETWORK_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// --- PIN DEFINITIONS ---
// Slot 1
const int IR1_PIN = 13;
const int SERVO1_PIN = 12;
const int LED1_R = 26;
const int LED1_Y = 27;
const int LED1_G = 14;

// Slot 2
const int IR2_PIN = 35;
const int SERVO2_PIN = 15;
const int LED2_R = 32;
const int LED2_Y = 33;
const int LED2_G = 25;

// Slot 3
const int IR3_PIN = 34;
const int SERVO3_PIN = 16;
const int LED3_R = 0;
const int LED3_Y = 2;
const int LED3_G = 4;

// --- STATE MANAGEMENT ---
// Status can be: "Free", "Booked", "Occupied"
String status1 = "Free";
String status2 = "Free";
String status3 = "Free";

String gate1 = "Closed";
String gate2 = "Closed";
String gate3 = "Closed";

// Timers for tracking "Booked" duration (Auto-close if car never arrives)
unsigned long bookedTime1 = 0;
unsigned long bookedTime2 = 0;
unsigned long bookedTime3 = 0;
const unsigned long BOOKING_TIMEOUT = 10000; // 10 seconds timeout for demo purposes

// --- HARDWARE OBJECTS ---
Servo servo1;
Servo servo2;
Servo servo3;
AsyncWebServer server(80);

// --- HELPER WRAPPER FUNCTIONS ---
void setLEDs(int slot, String state) {
  int r = 0, y = 0, g = 0;
  if(slot == 1) { r = LED1_R; y = LED1_Y; g = LED1_G; }
  else if(slot == 2) { r = LED2_R; y = LED2_Y; g = LED2_G; }
  else if(slot == 3) { r = LED3_R; y = LED3_Y; g = LED3_G; }

  // Turn all off first
  digitalWrite(r, LOW);
  digitalWrite(y, LOW);
  digitalWrite(g, LOW);

  if (state == "Free") digitalWrite(g, HIGH);
  else if (state == "Booked") digitalWrite(y, HIGH);
  else if (state == "Occupied") digitalWrite(r, HIGH);
}

void moveGate(int slot, String action) {
  Servo* s;
  int openAngle = 90;
  int closedAngle = 0;
  
  if (slot == 1) s = &servo1;
  else if (slot == 2) s = &servo2;
  else if (slot == 3) s = &servo3;

  if (action == "Open") {
    s->write(openAngle);
    if(slot == 1) gate1 = "Open";
    else if(slot == 2) gate2 = "Open";
    else if(slot == 3) gate3 = "Open";
  } else {
    s->write(closedAngle);
    if(slot == 1) gate1 = "Closed";
    else if(slot == 2) gate2 = "Closed";
    else if(slot == 3) gate3 = "Closed";
  }
}

void setup() {
  Serial.begin(115200);

  // --- PIN SETUP ---
  pinMode(IR1_PIN, INPUT);
  pinMode(LED1_R, OUTPUT); pinMode(LED1_Y, OUTPUT); pinMode(LED1_G, OUTPUT);
  servo1.attach(SERVO1_PIN);

  pinMode(IR2_PIN, INPUT);
  pinMode(LED2_R, OUTPUT); pinMode(LED2_Y, OUTPUT); pinMode(LED2_G, OUTPUT);
  servo2.attach(SERVO2_PIN);

  pinMode(IR3_PIN, INPUT);
  pinMode(LED3_R, OUTPUT); pinMode(LED3_Y, OUTPUT); pinMode(LED3_G, OUTPUT);
  servo3.attach(SERVO3_PIN);

  // Initial State Defaults
  setLEDs(1, "Free"); moveGate(1, "Closed");
  setLEDs(2, "Free"); moveGate(2, "Closed");
  setLEDs(3, "Free"); moveGate(3, "Closed");

  // --- FILE SYSTEM ---
  if(!SPIFFS.begin(true)){
    Serial.println("An Error has occurred while mounting SPIFFS");
    return;
  }

  // --- WIFI FIXTURE ---
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println(WiFi.localIP());

  // --- WEB ROUTES ---
  // Serve the UI files
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index.html", "text/html");
  });
  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/style.css", "text/css");
  });
  server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/script.js", "text/javascript");
  });

  // API to fetch State for UI
  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request){
    String json = "{";
    json += "\"1\": {\"status\":\"" + status1 + "\", \"gate\":\"" + gate1 + "\"},";
    json += "\"2\": {\"status\":\"" + status2 + "\", \"gate\":\"" + gate2 + "\"},";
    json += "\"3\": {\"status\":\"" + status3 + "\", \"gate\":\"" + gate3 + "\"}";
    json += "}";
    
    AsyncWebServerResponse *response = request->beginResponse(200, "application/json", json);
    response->addHeader("Access-Control-Allow-Origin", "*");
    request->send(response);
  });

  // API to Reserve Slot
  server.on("/reserve", HTTP_POST, [](AsyncWebServerRequest *request){
    if(request->hasParam("slot")){
      String slotId = request->getParam("slot")->value();
      
      if (slotId == "1" && status1 == "Free") {
          status1 = "Booked";
          setLEDs(1, status1);
          moveGate(1, "Open");
          bookedTime1 = millis();
      } else if (slotId == "2" && status2 == "Free") {
          status2 = "Booked";
          setLEDs(2, status2);
          moveGate(2, "Open");
          bookedTime2 = millis();
      } else if (slotId == "3" && status3 == "Free") {
          status3 = "Booked";
          setLEDs(3, status3);
          moveGate(3, "Open");
          bookedTime3 = millis();
      }
      
      String jsonResponse = "{\"success\": true}";
      AsyncWebServerResponse *response = request->beginResponse(200, "application/json", jsonResponse);
      response->addHeader("Access-Control-Allow-Origin", "*");
      request->send(response);
    } else {
      request->send(400, "text/plain", "Missing slot ID");
    }
  });

  server.begin();
}

void checkHardwareSensors() {
  // Assuming IR sensor outputs LOW when obstacle is detected
  bool car1 = digitalRead(IR1_PIN) == LOW;
  bool car2 = digitalRead(IR2_PIN) == LOW;
  bool car3 = digitalRead(IR3_PIN) == LOW;

  unsigned long currentMillis = millis();

  // --- Slot 1 Logic ---
  if (car1 && status1 != "Occupied") {
    // Car has arrived
    status1 = "Occupied";
    setLEDs(1, status1);
    delay(2000); // Wait 2 secs for car to fully enter
    moveGate(1, "Closed");
  } else if (!car1 && status1 == "Occupied") {
    // Car has left
    status1 = "Free";
    setLEDs(1, status1);
    moveGate(1, "Closed");
  } else if (!car1 && status1 == "Booked" && (currentMillis - bookedTime1 > BOOKING_TIMEOUT)) {
      // Booking timeout! Car never showed up.
      status1 = "Free";
      setLEDs(1, status1);
      moveGate(1, "Closed");
  }

  // --- Slot 2 Logic ---
  // (Repeat the same pattern for slot 2)
  if (car2 && status2 != "Occupied") {
    status2 = "Occupied";
    setLEDs(2, status2);
    delay(2000);
    moveGate(2, "Closed");
  } else if (!car2 && status2 == "Occupied") {
    status2 = "Free";
    setLEDs(2, status2);
    moveGate(2, "Closed");
  } else if (!car2 && status2 == "Booked" && (currentMillis - bookedTime2 > BOOKING_TIMEOUT)) {
      status2 = "Free";
      setLEDs(2, status2);
      moveGate(2, "Closed");
  }

   // --- Slot 3 Logic ---
  // (Repeat the same pattern for slot 3)
  if (car3 && status3 != "Occupied") {
    status3 = "Occupied";
    setLEDs(3, status3);
    delay(2000);
    moveGate(3, "Closed");
  } else if (!car3 && status3 == "Occupied") {
    status3 = "Free";
    setLEDs(3, status3);
    moveGate(3, "Closed");
  } else if (!car3 && status3 == "Booked" && (currentMillis - bookedTime3 > BOOKING_TIMEOUT)) {
      status3 = "Free";
      setLEDs(3, status3);
      moveGate(3, "Closed");
  }
}

void loop() {
  // constantly check if a car has arrived or left the parking spots
  checkHardwareSensors();
  delay(100); 
}
