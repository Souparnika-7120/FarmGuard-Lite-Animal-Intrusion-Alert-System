// FarmGuard Lite - CHILD NODE (sensor unit)
// ESP32 + HC-SR501 PIR + HC-SR04 ultrasonic + ESP-NOW

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

// ---------- Settings ----------
// Replace with the MAC address printed by the parent node
uint8_t parentMac[] = {0x24, 0x6F, 0x28, 0x00, 0x00, 0x00};

const uint8_t NODE_ID = 1;               // 1 to 5, unique for each child
const uint8_t WIFI_CHANNEL = 1;          // same on parent
const int THRESHOLD_CM = 50;             // intrusion distance
const unsigned long VERIFY_MS = 3000;    // time allowed to confirm after PIR
const unsigned long COOLDOWN_MS = 10000; // gap between alerts
const unsigned long HEARTBEAT_MS = 30000;

// ---------- Pins ----------
const int PIR_PIN = 27;
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;  // use a voltage divider: ECHO is 5V

// ---------- Message (must match parent) ----------
enum MsgType : uint8_t { MSG_HEARTBEAT = 0, MSG_INTRUSION = 1 };

struct __attribute__((packed)) Message {
  uint8_t nodeId;
  uint8_t type;
  uint16_t distanceCm;
  uint32_t count;
};

uint32_t intrusionCount = 0;
unsigned long lastAlert = 0, lastHeartbeat = 0;
bool hasAlerted = false;
volatile bool sendDone = false, sendOk = false;

// Callback signature changed in ESP-IDF 5.5 (Arduino core 3.3)
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void onSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
#else
void onSent(const uint8_t *mac, esp_now_send_status_t status) {
#endif
  sendOk = (status == ESP_NOW_SEND_SUCCESS);
  sendDone = true;
}

bool sendMessage(MsgType type, uint16_t distance) {
  Message msg = {NODE_ID, type, distance, intrusionCount};
  for (int attempt = 1; attempt <= 3; attempt++) {
    sendDone = false;
    sendOk = false;
    if (esp_now_send(parentMac, (uint8_t *)&msg, sizeof(msg)) == ESP_OK) {
      unsigned long start = millis();
      while (!sendDone && millis() - start < 200) delay(1);
      if (sendOk) return true;
    }
    delay(100);
  }
  return false;
}

// Returns distance in cm, or -1 if there is no echo
int readOnce() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2;
}

// Median of 3 readings to remove spikes
int readDistance() {
  int a = readOnce(); delay(60);
  int b = readOnce(); delay(60);
  int c = readOnce();
  return max(min(a, b), min(max(a, b), c));
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  WiFi.mode(WIFI_STA);
  delay(100);
  esp_wifi_set_channel(WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed, restarting");
    delay(2000);
    ESP.restart();
  }
  esp_now_register_send_cb(onSent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, parentMac, 6);
  peer.channel = WIFI_CHANNEL;
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) Serial.println("Add peer failed");

  Serial.println("Warming up PIR (30 s)...");
  delay(30000);
  sendMessage(MSG_HEARTBEAT, 0);
  lastHeartbeat = millis();
  Serial.println("Child node ready");
}

void loop() {
  bool cooledDown = !hasAlerted || millis() - lastAlert >= COOLDOWN_MS;

  if (cooledDown && digitalRead(PIR_PIN) == HIGH) {
    Serial.println("Motion detected, verifying...");
    unsigned long start = millis();
    while (millis() - start < VERIFY_MS) {
      int d = readDistance();
      if (d > 0 && d <= THRESHOLD_CM) {
        intrusionCount++;
        bool ok = sendMessage(MSG_INTRUSION, d);
        Serial.printf("INTRUSION at %d cm, send %s\n", d, ok ? "OK" : "FAILED");
        lastAlert = millis();
        hasAlerted = true;
        break;
      }
      delay(100);
    }
  }

  if (millis() - lastHeartbeat >= HEARTBEAT_MS) {
    sendMessage(MSG_HEARTBEAT, 0);
    lastHeartbeat = millis();
  }
  delay(50);
}
