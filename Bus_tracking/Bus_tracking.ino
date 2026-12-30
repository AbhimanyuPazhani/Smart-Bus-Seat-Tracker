#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Bus Ticket Monitoring"
#define BLYNK_AUTH_TOKEN    "YOUR_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASSWORD";

const int TOTAL_SEATS = 50;
const uint8_t KEYPAD_ADDR = 0x20;     // PCF8574A boards use 0x38
const double STOP_RADIUS_M = 60;

struct Stop { const char* name; double lat, lon; int onboard; };
// Fill in coordinates from Google Maps
Stop stops[] = {
  {"Alagappa Engineering", 0.0, 0.0, 0},
  {"CSIR-CECRI",  0.0, 0.0, 0},
  {"Alagappa Mgt",0.0, 0.0, 0},
  {"Railway Stn", 0.0, 0.0, 0}
};
const int STOPS = sizeof(stops) / sizeof(stops[0]);

LiquidCrystal_I2C lcd(0x27, 16, 2);
TinyGPSPlus gps;
SoftwareSerial gpsSerial(D7, -1);     // receive only
BlynkTimer timer;

int atStop = -1, dest = -1, count = 0;
char pending = 0;                     // stop number not yet confirmed

int freeSeats() {
  int n = TOTAL_SEATS;
  for (int i = 0; i < STOPS; i++) n -= stops[i].onboard;
  return n;
}

bool gpsOk() { return gps.location.isValid() && gps.location.age() < 3000; }

void line(int row, String s) {
  while (s.length() < 16) s += ' ';
  lcd.setCursor(0, row);
  lcd.print(s.substring(0, 16));
}

void showHome() {
  line(0, !gpsOk() ? "No GPS signal" : atStop >= 0 ? stops[atStop].name : "On the way");
  line(1, "Seats: " + String(freeSeats()));
}

void resetEntry() { dest = -1; count = 0; pending = 0; showHome(); }

char scanKeypad() {
  const char keys[4][4] = {{'1','2','3','A'},{'4','5','6','B'},
                           {'7','8','9','C'},{'*','0','#','D'}};
  for (int r = 0; r < 4; r++) {
    Wire.beginTransmission(KEYPAD_ADDR);
    Wire.write(0xFF & ~(1 << r));
    Wire.endTransmission();
    if (Wire.requestFrom(KEYPAD_ADDR, (uint8_t)1) != 1) return 0;
    uint8_t v = Wire.read();
    for (int c = 0; c < 4; c++)
      if (!(v & (0x10 << c))) return keys[r][c];
  }
  return 0;
}

void onDigit(char k) {
  if (k < '0' || k > '9') return;
  if (dest < 0) {
    if (k >= '1' && k < '1' + STOPS) {
      pending = k;
      line(0, stops[k - '1'].name);
      line(1, "Press Enter");
    }
  } else {
    int n = count * 10 + (k - '0');
    if (n <= TOTAL_SEATS) count = n;
    line(1, "Tickets: " + String(count));
  }
}

void onEnter() {
  if (dest < 0) {
    if (!pending) return;
    int s = pending - '1';
    if (s == atStop) { line(1, "Already here"); return; }
    dest = s;
    line(0, stops[dest].name);
    line(1, "Tickets: ");
  } else if (count > freeSeats()) {
    count = 0;
    line(1, "Not enough seats");
  } else if (count > 0) {
    stops[dest].onboard += count;
    resetEntry();
  }
}

void checkStop() {
  int found = -1;
  if (gpsOk()) {
    for (int i = 0; i < STOPS; i++) {
      if (stops[i].lat == 0) continue;
      if (TinyGPSPlus::distanceBetween(gps.location.lat(), gps.location.lng(),
            stops[i].lat, stops[i].lon) < STOP_RADIUS_M) { found = i; break; }
    }
  }
  if (found != atStop) {
    atStop = found;
    if (atStop >= 0) stops[atStop].onboard = 0;   // passengers get down
    if (dest < 0 && !pending) showHome();
  }
}

void sendData() {
  checkStop();
  if (dest < 0 && !pending) showHome();
  if (!Blynk.connected()) return;
  Blynk.virtualWrite(V0, freeSeats());
  if (gpsOk()) {
    Blynk.virtualWrite(V1, String(gps.location.lat(), 6));
    Blynk.virtualWrite(V2, String(gps.location.lng(), 6));
    Blynk.virtualWrite(V3, gps.speed.kmph());
  }
  Blynk.virtualWrite(V4, !gpsOk() ? "No GPS" : atStop >= 0 ? stops[atStop].name : "On the way");
}

void setup() {
  gpsSerial.begin(9600);
  Wire.begin(D2, D1);
  lcd.init();
  lcd.backlight();
  pinMode(D5, INPUT_PULLUP);
  pinMode(D6, INPUT_PULLUP);
  WiFi.begin(WIFI_SSID, WIFI_PASS);   // keypad works even without Wi-Fi
  Blynk.config(BLYNK_AUTH_TOKEN);
  timer.setInterval(2000L, sendData);
  showHome();
}

void loop() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());
  if (WiFi.status() == WL_CONNECTED) Blynk.run();
  timer.run();

  static unsigned long last = 0;
  static char oldKey = 0;
  static bool oldEnter = false, oldCancel = false;
  if (millis() - last < 40) return;   // debounce
  last = millis();

  char k = scanKeypad();
  if (k && k != oldKey) onDigit(k);
  oldKey = k;

  bool e = digitalRead(D5) == LOW, c = digitalRead(D6) == LOW;
  if (e && !oldEnter) onEnter();
  if (c && !oldCancel) resetEntry();
  oldEnter = e;
  oldCancel = c;
}