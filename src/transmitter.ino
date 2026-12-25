// uart-fs | Board A drives both signals.
const byte DATA_PIN = 3;
const byte CLOCK_PIN = 2;

void setup() {
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  digitalWrite(CLOCK_PIN, LOW);
  digitalWrite(DATA_PIN, LOW);
}

void sendByte(byte value) {
  for (int bitIndex = 7; bitIndex >= 0; --bitIndex) {
    digitalWrite(DATA_PIN, (value >> bitIndex) & 1);
    delay(1);
    digitalWrite(CLOCK_PIN, HIGH);
    delay(1);
    digitalWrite(CLOCK_PIN, LOW);
  }
}

void loop() {
  delay(1000);
  const char message[] = "Hello World\n";
  for (size_t i = 0; i < sizeof(message) - 1; ++i) {
    sendByte(message[i]);
  }
  digitalWrite(DATA_PIN, LOW);
}
