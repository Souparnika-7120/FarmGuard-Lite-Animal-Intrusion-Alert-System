// FarmGuard Lite - PARENT NODE (central alert unit)
// ESP32 + buzzer + LED + 0.96" I2C OLED (SSD1306) + ESP-NOW
// Libraries: Adafruit SSD1306, Adafruit GFX

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Settings ----------
const uint8_t WIFI_CHANNEL = 1;           // same on child
const int MAX_NODES = 5;
const unsigned long ALARM_MS = 10000;
const unsigned long OFFLINE_MS = 90000;   // 3 missed heartbeats

// ---------- Pins ----------
const int BUZZER_PIN = 25;  // active buzzer
const int LED_PIN = 26;
const int BUTTON_PIN = 33;  // button to GND, silences alarm
// OLED: SDA = 21, SCL = 22

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool oledOk = false;

// ---------- Message (must match child) ----------
enum MsgType : uint8_t { MSG_HEARTBEAT = 0, MSG_INTRUSION = 1 };

struct __attribute__((packed)) Message {
  uint8_t nodeId;
  uint8_t type;
  uint16_t distanceCm;
  uint32_t count;
};

struct Node {
  bool seen;
  unsigned long lastSeen;
  uint32_t count;
};

Node nodes[MAX_NODES];
QueueHandle_t msgQueue;
bool alarmOn = false;
unsigned long alarmStart = 0, lastRefresh = 0;
uint8_t alarmNode = 0;
uint16_t alarmDistance = 0;

// Receive callback only queues the data; loop() does the work
#if ESP_ARDUINO_VERSION_MAJOR >= 3
void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
#else
void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
#endif
  if (len != sizeof(Message)) return;
  Message msg;
  memcpy(&msg, data, sizeof(msg));
  xQueueSend(msgQueue, &msg, 0);
}

void updateDisplay() {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.setTextSize(1);

  if (alarmOn) {
    display.setTextSize(2);
    display.println("INTRUSION");
    display.println("DETECTED!");
    display.setTextSize(1);
    display.printf("\nNode %u  %u cm\n", alarmNode, alarmDistance);
  } else {
    display.println("FarmGuard Lite");
    bool any = false;
    for (int i = 0; i < MAX_NODES; i++) {
      if (!nodes[i].seen) continue;
      any = true;
      bool online = millis() - nodes[i].lastSeen < OFFLINE_MS;
      display.printf("Node %d: %s  %lu\n", i + 1, online ? "OK" : "OFFLINE",
                     (unsigned long)nodes[i].count);
    }
    if (!any) display.println("Waiting for nodes...");
  }
  display.display();
}

void stopAlarm() {
  alarmOn = false;
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  updateDisplay();
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  oledOk = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!oledOk) Serial.println("OLED not found");

  msgQueue = xQueueCreate(10, sizeof(Message));

  WiFi.mode(WIFI_STA);
  delay(100);
  esp_wifi_set_channel(WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);

  uint8_t mac[6];
  esp_wifi_get_mac(WIFI_IF_STA, mac);
  Serial.printf("Parent MAC: {0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X}\n",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed, restarting");
    delay(2000);
    ESP.restart();
  }
  esp_now_register_recv_cb(onReceive);
  updateDisplay();
}

void loop() {
  Message msg;
  while (xQueueReceive(msgQueue, &msg, 0) == pdTRUE) {
    if (msg.nodeId < 1 || msg.nodeId > MAX_NODES) continue;
    Node &n = nodes[msg.nodeId - 1];
    n.seen = true;
    n.lastSeen = millis();
    n.count = msg.count;

    // Read by dashboard/index.html: FG,node,type,distance,count
    Serial.printf("FG,%u,%u,%u,%lu\n", msg.nodeId, msg.type, msg.distanceCm,
                  (unsigned long)msg.count);

    if (msg.type == MSG_INTRUSION) {
      alarmOn = true;
      alarmStart = millis();
      alarmNode = msg.nodeId;
      alarmDistance = msg.distanceCm;
      Serial.printf("INTRUSION: node %u, %u cm\n", alarmNode, alarmDistance);
      updateDisplay();
    }
  }

  if (alarmOn) {
    bool on = ((millis() - alarmStart) / 300) % 2 == 0;  // beep and blink
    digitalWrite(BUZZER_PIN, on);
    digitalWrite(LED_PIN, on);
    if (digitalRead(BUTTON_PIN) == LOW || millis() - alarmStart >= ALARM_MS) {
      stopAlarm();
    }
  } else if (millis() - lastRefresh >= 1000) {
    lastRefresh = millis();
    updateDisplay();
  }
  delay(10);
}
