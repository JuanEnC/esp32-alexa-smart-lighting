#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

// Sinric Pro Credentials
#define APP_KEY    "YOUR_SINRIC_PRO_APP_KEY"
#define APP_SECRET "YOUR_SINRIC_PRO_APP_SECRET"
#define ID_LUZ_1   "YOUR_DEVICE_ID_LIGHT_1"
#define ID_LUZ_2   "YOUR_DEVICE_ID_LIGHT_2"

// Network Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Hardware Pin Definitions
const uint8_t RELAY_1_PIN = 14;
const uint8_t RELAY_2_PIN = 27;

// Connection Status Callbacks
void onConnected() {
    Serial.println("[SinricPro] Connected to cloud successfully.");
}

void onDisconnected() {
    Serial.println("[SinricPro] Disconnected from cloud. Checking network or credentials.");
}

// Device Control Callbacks
bool onPowerState1(const String &deviceId, bool &state) {
    Serial.printf("[Light 1] Command received: %s\n", state ? "ON" : "OFF");
    digitalWrite(RELAY_1_PIN, state ? LOW : HIGH);
    return true;
}

bool onPowerState2(const String &deviceId, bool &state) {
    Serial.printf("[Light 2] Command received: %s\n", state ? "ON" : "OFF");
    digitalWrite(RELAY_2_PIN, state ? HIGH : LOW);
    return true;
}

// Network Initialization
void setupWiFi() {
    Serial.printf("\n[WiFi] Connecting to %s", ssid);
    WiFi.begin(ssid, password);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.printf("\n[WiFi] Connected. Local IP: %s\n", WiFi.localIP().toString().c_str());
}

void setup() {
    Serial.begin(115200);

    // GPIO Configuration
    pinMode(RELAY_1_PIN, OUTPUT);
    pinMode(RELAY_2_PIN, OUTPUT);

    // Initial State Execution (Default: OFF)
    digitalWrite(RELAY_1_PIN, HIGH); 
    digitalWrite(RELAY_2_PIN, LOW);

    setupWiFi();

    // Sinric Pro Device Registration
    SinricProSwitch &switch1 = SinricPro[ID_LUZ_1];
    switch1.onPowerState(onPowerState1);

    SinricProSwitch &switch2 = SinricPro[ID_LUZ_2];
    switch2.onPowerState(onPowerState2);

    // Callback Registration
    SinricPro.onConnected(onConnected);
    SinricPro.onDisconnected(onDisconnected);

    // Service Initialization
    SinricPro.begin(APP_KEY, APP_SECRET);
}

void loop() {
    SinricPro.handle();
}