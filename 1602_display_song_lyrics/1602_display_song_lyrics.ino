#include <LiquidCrystal.h>

// LCD pin configuration
const int rs = 12;
const int en = 11;
const int d4 = 5;
const int d5 = 4;
const int d6 = 3;
const int d7 = 2;
const int ct = 9; // optional backlight PWM pin

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Lyrics stored as C-strings
const char *lyrics[] = {
  "Do you think I have",
  "forgotten?",
  "Do you think I have",
  "forgotten?",
  "Do you think I have",
  "forgotten about you?",
  "Do you think I have",
  "forgotten?",
  "Do you think I have",
  "forgotten?",
  "Do you think I have",
  "forgotten about you?",
  "And there was",
  "something 'bout you",
  "that now I can't",
  "remember",
  "It's the same damn",
  "thing that made my",
  "heart surrender",
  "And I miss you on",
  "a train, I miss you",
  "in the morning",
  "I never know what",
  "to think about"
};

const int totalLines = sizeof(lyrics) / sizeof(lyrics[0]);

// Print up to 16 characters of a string
void print16(const char *src) {
  char buf[17]; // 16 chars + null terminator
  int i = 0;
  while (i < 16 && src[i] != '\0') {
    buf[i] = src[i];
    i++;
  }
  while (i < 16) buf[i++] = ' '; // pad with spaces
  buf[16] = '\0';
  lcd.print(buf);
}

void setup() {
  lcd.begin(16, 2);
  lcd.clear();

  // Optional backlight control
  pinMode(ct, OUTPUT);
  analogWrite(ct, 120); // adjust brightness (0-255)
  delay(50); // allow LCD to stabilize
}

void loop() {
  for (int i = 0; i < totalLines; i += 2) {
    lcd.clear();
    delay(50); // small delay after clear

    lcd.setCursor(0, 0);
    print16(lyrics[i]);

    if (i + 1 < totalLines) {
      lcd.setCursor(0, 1);
      print16(lyrics[i + 1]);
    }

    delay(3000); // display each pair for 3 seconds
  }
}
