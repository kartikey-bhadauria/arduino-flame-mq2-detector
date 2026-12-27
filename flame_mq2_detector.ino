const int flamePin = 2;
const int gasPin = A0;
const int builtInLedPin = LED_BUILTIN;
const int normalLedPin = 7; // Green: SAFE, or blinks with Red when BOTH active
const int alarmLedPin = 8;  // Red: solid = gas only, blinks = both / fire

const bool FLAME_ACTIVE_LOW = true;
const int GAS_ON_THRESHOLD = 420;
const int GAS_OFF_THRESHOLD = 380;

const unsigned long SAMPLE_INTERVAL_MS = 500;
const unsigned long BLINK_INTERVAL_MS = 180;

bool gasLatched = false;
bool fireDetected = false;
bool blinkState = false;

unsigned long lastSampleMs = 0;
unsigned long lastBlinkMs = 0;

void setup() {
  pinMode(flamePin, INPUT);
  pinMode(builtInLedPin, OUTPUT);
  pinMode(normalLedPin, OUTPUT);
  pinMode(alarmLedPin, OUTPUT);

  digitalWrite(builtInLedPin, LOW);
  digitalWrite(normalLedPin, LOW);
  digitalWrite(alarmLedPin, LOW);

  Serial.begin(9600);
  Serial.println("FIRE & GAS SENSOR TEST");
  Serial.println("----------------------");
}

void loop() {
  unsigned long now = millis();

  // 1. Sample sensors and log status
  if (now - lastSampleMs >= SAMPLE_INTERVAL_MS) {
    lastSampleMs = now;

    int flameRaw = digitalRead(flamePin);
    int gas = analogRead(gasPin);

    fireDetected = FLAME_ACTIVE_LOW ? (flameRaw == LOW) : (flameRaw == HIGH);

    if (!gasLatched && gas >= GAS_ON_THRESHOLD) {
      gasLatched = true;
    } else if (gasLatched && gas <= GAS_OFF_THRESHOLD) {
      gasLatched = false;
    }

    bool bothActive = fireDetected && gasLatched;
    bool danger = fireDetected || gasLatched;

    Serial.print("Flame Sensor: ");
    Serial.print(fireDetected ? "DETECTED" : "NORMAL");
    Serial.print(" | MQ2 Value: ");
    Serial.print(gas);
    Serial.print(" | Gas Status: ");
    Serial.print(gasLatched ? "WARNING" : "NORMAL");
    Serial.print(" | System: ");
    if (bothActive) {
      Serial.println("CRITICAL (BOTH)");
    } else if (danger) {
      Serial.println("DANGER");
    } else {
      Serial.println("SAFE");
    }
  }

  // 2. Update blink timer
  if (now - lastBlinkMs >= BLINK_INTERVAL_MS) {
    lastBlinkMs = now;
    blinkState = !blinkState;
  }

  // 3. Drive LEDs according to state
  bool bothActive = fireDetected && gasLatched;
  bool gasOnly = gasLatched && !fireDetected;
  bool fireOnly = fireDetected && !gasLatched;

  if (!fireDetected && !gasLatched) {
    // Normal / SAFE state
    digitalWrite(normalLedPin, HIGH);
    digitalWrite(alarmLedPin, LOW);
    digitalWrite(builtInLedPin, LOW);
  } else if (gasOnly) {
    // Gas leak only: Alarm LED solid ON
    digitalWrite(normalLedPin, LOW);
    digitalWrite(alarmLedPin, HIGH);
    digitalWrite(builtInLedPin, HIGH);
  } else if (bothActive) {
    // Both fire and gas active: BOTH LEDs blink
    uint8_t level = blinkState ? HIGH : LOW;
    digitalWrite(normalLedPin, level);
    digitalWrite(alarmLedPin, level);
    digitalWrite(builtInLedPin, level);
  } else if (fireOnly) {
    // Fire only: Alarm LED slow blink
    digitalWrite(normalLedPin, LOW);
    digitalWrite(alarmLedPin, (now / 500) % 2 == 0 ? HIGH : LOW);
    digitalWrite(builtInLedPin, HIGH);
  }
}