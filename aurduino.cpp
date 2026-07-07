const byte anemometerPin = 2;
volatile unsigned int pulseCount = 0;

unsigned long lastCalcTime = 0;
const unsigned long calcInterval = 3000;   // 3 seconds
const float windFactor = 2.4;              // conversion factor Hz → km/h

// --- Debounce Variables ---
volatile unsigned long lastPulseTime = 0;
const unsigned long debounceDelay = 15;    // ignore pulses faster than 15ms

// --- Gust Tracking ---
float maxWindSpeed = 0;   // highest speed seen
float avgWindSpeed = 0;   // rolling average
int sampleCount = 0;

// Interrupt Service Routine
void countPulse() {
  unsigned long currentTime = millis();
  if (currentTime - lastPulseTime > debounceDelay) {
    pulseCount++;
    lastPulseTime = currentTime;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("Weather Station Starting (Debounce + Gust Tracking)...");
  pinMode(anemometerPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(anemometerPin), countPulse, FALLING);
  lastCalcTime = millis();
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastCalcTime >= calcInterval) {
    noInterrupts();
    unsigned int currentPulses = pulseCount;
    pulseCount = 0;
    interrupts();

    // Calculate current wind speed
    float currentHz = (float)currentPulses / (calcInterval / 1000.0);
    float windSpeedKmh = currentHz * windFactor;

    // Update rolling average and gust
    avgWindSpeed = ((avgWindSpeed * sampleCount) + windSpeedKmh) / (sampleCount + 1);
    sampleCount++;
    if (windSpeedKmh > maxWindSpeed) maxWindSpeed = windSpeedKmh;

    // Print results
    Serial.print("Pulses in 3s: ");
    Serial.print(currentPulses);
    Serial.print("  |  Current: ");
    Serial.print(windSpeedKmh);
    Serial.print(" km/h  |  Avg: ");
    Serial.print(avgWindSpeed);
    Serial.print(" km/h  |  Gust: ");
    Serial.print(maxWindSpeed);
    Serial.println(" km/h");

    lastCalcTime = currentTime;
  }
}
