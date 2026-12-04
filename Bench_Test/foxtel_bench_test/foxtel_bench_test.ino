// Foxtel opto board bench test - ESP32 DevKit V1 (esp32dev), no HA/WiFi needed.
// Serial Monitor at 115200, line ending "Newline". Commands:
//   3 7     -> press wire pair W3+W7 for 200 ms (one button)
//   3 7 1000-> same, held 1000 ms
//   on 5    -> turn opto for W5 on (stays on)     off 5 -> off
//   all     -> walk each opto on 1 s in turn (check the LED/continuity)
//   scan    -> press every pair (45) with 1.5 s gaps, printing each pair
//   x       -> all off

const int W[10] = {32, 33, 25, 26, 27, 14, 13, 23, 22, 21};  // W0..W9 -> OK1..OK10

void allOff() { for (int i = 0; i < 10; i++) digitalWrite(W[i], LOW); }

void press(int a, int b, int ms) {
  Serial.printf("Press W%d + W%d for %d ms\n", a, b, ms);
  digitalWrite(W[a], HIGH); digitalWrite(W[b], HIGH);
  delay(ms);
  allOff();
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 10; i++) { pinMode(W[i], OUTPUT); digitalWrite(W[i], LOW); }
  delay(500);
  Serial.println("\nFoxtel bench test ready. Type: '3 7', 'on 5', 'off 5', 'all', 'scan', 'x'");
}

void loop() {
  if (!Serial.available()) return;
  String s = Serial.readStringUntil('\n'); s.trim();
  if (s.length() == 0) return;

  int a, b, ms;
  if (s == "x") { allOff(); Serial.println("All off"); }
  else if (s == "all") {
    for (int i = 0; i < 10; i++) {
      Serial.printf("W%d (GPIO %d, OK%d) on\n", i, W[i], i + 1);
      digitalWrite(W[i], HIGH); delay(1000); digitalWrite(W[i], LOW); delay(200);
    }
    Serial.println("Walk done");
  }
  else if (s == "scan") {
    for (int i = 0; i < 10; i++)
      for (int j = i + 1; j < 10; j++) { press(i, j, 200); delay(1500); }
    Serial.println("Scan done");
  }
  else if (sscanf(s.c_str(), "on %d", &a) == 1 && a >= 0 && a < 10) { digitalWrite(W[a], HIGH); Serial.printf("W%d ON\n", a); }
  else if (sscanf(s.c_str(), "off %d", &a) == 1 && a >= 0 && a < 10) { digitalWrite(W[a], LOW); Serial.printf("W%d off\n", a); }
  else {
    int n = sscanf(s.c_str(), "%d %d %d", &a, &b, &ms);
    if (n >= 2 && a >= 0 && a < 10 && b >= 0 && b < 10 && a != b) press(a, b, n == 3 ? ms : 200);
    else Serial.println("?? Try '3 7', 'on 5', 'all', 'scan', 'x'");
  }
}
