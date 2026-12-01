// NRB Easy Code Box - button ladder test (Claude, NRB session, 2026-12-01)
// Board: ESP32-C3 + SSD1306 0.42" 72x40. Library: U8g2.
// Shows mV of LEFT (GPIO0) and RIGHT (GPIO1) ladders and which buttons are pressed.
// OLED pins are not confirmed: the code tries SDA5/SCL6, then SDA8/SCL9 (I2C address 0x3C).
#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

const int PIN_L = 0, PIN_R = 1;
// Nominal ladder (docs/BUTTON-LADDER.md): 3.3k pull-up, series 270/510/1k/2k, each button shorts its resistor.
const float VCC_MV = 3300, RP = 3300;
const float RS[4] = {270, 510, 1000, 2000};
const int MAX_ERR_MV = 30;   // farther than this from every state -> invalid
float tableMv[16];

U8G2_SSD1306_72X40_ER_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
int oledSda = -1, oledScl = -1;

bool probeOled(int sda, int scl) {
  Wire.begin(sda, scl);
  Wire.beginTransmission(0x3C);
  if (Wire.endTransmission() == 0) return true;
  Wire.end();
  return false;
}

int readMv(int pin) {
  long sum = 0;
  for (int i = 0; i < 32; i++) sum += analogReadMilliVolts(pin);
  return sum / 32;
}

// returns 4-bit mask (bit0 = button 1), or -1 if no state is close
int decode(int mv) {
  int best = -1; float bestErr = 1e9;
  for (int m = 0; m < 16; m++) {
    float e = fabs(mv - tableMv[m]);
    if (e < bestErr) { bestErr = e; best = m; }
  }
  return bestErr <= MAX_ERR_MV ? best : -1;
}

void maskText(int mask, char *out) {   // "1.3." style, "????" if invalid
  for (int i = 0; i < 4; i++) out[i] = (mask < 0) ? '?' : ((mask >> i) & 1 ? '1' + i : '.');
  out[4] = 0;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  for (int m = 0; m < 16; m++) {
    float s = 0;
    for (int i = 0; i < 4; i++) if (!((m >> i) & 1)) s += RS[i];
    tableMv[m] = VCC_MV * s / (RP + s);
  }
  if (probeOled(5, 6)) { oledSda = 5; oledScl = 6; }
  else if (probeOled(8, 9)) { oledSda = 8; oledScl = 9; }
  Serial.printf("OLED: %s SDA=%d SCL=%d\n", oledSda < 0 ? "NOT FOUND" : "found", oledSda, oledScl);
  if (oledSda >= 0) { oled.begin(); oled.setFont(u8g2_font_5x8_tf); }
}

void loop() {
  int mvL = readMv(PIN_L), mvR = readMv(PIN_R);
  char tL[5], tR[5];
  maskText(decode(mvL), tL);
  maskText(decode(mvR), tR);
  Serial.printf("L %4d mV [%s]   R %4d mV [%s]\n", mvL, tL, mvR, tR);
  if (oledSda >= 0) {
    char line[16];
    oled.clearBuffer();
    snprintf(line, sizeof line, "L%4d %s", mvL, tL); oled.drawStr(0, 9, line);
    snprintf(line, sizeof line, "R%4d %s", mvR, tR); oled.drawStr(0, 20, line);
    snprintf(line, sizeof line, "OLED %d/%d", oledSda, oledScl); oled.drawStr(0, 38, line);
    oled.sendBuffer();
  }
  delay(200);
}
