void setup() {
  Serial.begin(9600);    // Serial monitor (USB)
  Serial1.begin(9600);   // Serial1 untuk komunikasi ke device
  
  while (!Serial);       // Tunggu serial monitor aktif
  Serial.println("Monitoring UART RX (Serial1)...");
}

void loop() {
  while (Serial1.available()) {
    byte data = Serial1.read(); // Baca byte mentah
    if (data != 0x00){
      Serial.print("0x");
      if (data < 0x10) Serial.print("0"); // padding jika < 0x10
      Serial.println(data, HEX);  // Cetak dalam hex
    }
  }
}
