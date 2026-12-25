// uart-fs | Board B samples DATA on each rising edge of CLOCK.
const byte DATA_PIN = 3;
const byte CLOCK_PIN = 2;
const unsigned long GAP_MS = 20;

bool previousClock;
bool synchronizedLink = false;
unsigned long lastRise;
byte value = 0;
byte bitCount = 0;

void setup() {
  pinMode(DATA_PIN, INPUT);
  pinMode(CLOCK_PIN, INPUT);
  Serial.begin(9600);
  previousClock = digitalRead(CLOCK_PIN);
  lastRise = millis();
}

void loop() {
  bool clockHigh = digitalRead(CLOCK_PIN);
  if (clockHigh && !previousClock) {
    unsigned long now = millis();
    if (now - lastRise >= GAP_MS) {
      synchronizedLink = true;
      bitCount = 0;
      value = 0;
    }
    lastRise = now;
    if (synchronizedLink) {
      value = (value << 1) | digitalRead(DATA_PIN);
      if (++bitCount == 8) {
        Serial.write(value);
        value = 0;
        bitCount = 0;
      }
    }
  }
  previousClock = clockHigh;
}
