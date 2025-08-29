const int pinTX = 2; // TX dari device
const int pinRX = 3; // RX dari device

bool lastTXState = HIGH;
bool lastRXState = HIGH;

unsigned long lastPrintTimeTX = 0;
unsigned long lastPrintTimeRX = 0;
const unsigned long debounceDelay = 10; // minimal delay antar deteksi

void setup() {
  pinMode(pinTX, INPUT_PULLUP); // asumsikan idle = HIGH
  pinMode(pinRX, INPUT_PULLUP);
  
  Serial.begin(9600);
  while (!Serial); // tunggu serial aktif
  
  Serial.println("Monitoring TX/RX activity...");
}

void loop() {
  bool currentTX = digitalRead(pinTX);
  bool currentRX = digitalRead(pinRX);
  unsigned long now = millis();

  // Deteksi perubahan pada TX device
  if (currentTX != lastTXState && (now - lastPrintTimeTX > debounceDelay)) {
    Serial.println("Aktivitas Terdeteksi pada TX device");
    lastTXState = currentTX;
    lastPrintTimeTX = now;
  }

  // Deteksi perubahan pada RX device
  if (currentRX != lastRXState && (now - lastPrintTimeRX > debounceDelay)) {
    Serial.println("Aktivitas Terdeteksi pada RX device");
    lastRXState = currentRX;
    lastPrintTimeRX = now;
  }
}
