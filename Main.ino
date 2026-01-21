#define MIC_PIN A0
#define RED_PIN 8
#define YELLOW_PIN 9
#define GREEN_PIN 10

// Ambulance siren frequency range (Hz)
#define AMBULANCE_FREQ_MIN 600
#define AMBULANCE_FREQ_MAX 1500

// Microphone reading variables
unsigned long startTime = 0;
int prevValue = 0;
int crossings = 0;
float frequency = 0;
int midpoint = 512; // Auto-calibrated midpoint

// Traffic light control variables
unsigned long lightStartTime = 0;
int currentLight = 0; // 0 = RED, 1 = YELLOW, 2 = GREEN

// Light durations (in milliseconds)
const unsigned long RED_DURATION = 5000;
const unsigned long YELLOW_DURATION = 3000;
const unsigned long GREEN_DURATION = 5000;
const unsigned long AMBULANCE_GREEN_DURATION = 10000;

unsigned long currentLightDuration = RED_DURATION;

// Ambulance detection status
bool ambulanceDetected = false;
unsigned long ambulanceStartTime = 0;
bool ambulanceActive = false;

void setup() {
  Serial.begin(9600);

  // Traffic light pin setup
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);

  // Calibrate microphone midpoint
  Serial.println("Calibrating microphone...");
  long sum = 0;
  for (int i = 0; i < 500; i++) {
    sum += analogRead(MIC_PIN);
    delay(2);
  }
  midpoint = sum / 500;
  Serial.print("Calibrated midpoint: ");
  Serial.println(midpoint);

  startTime = micros();
  lightStartTime = millis();
}

void loop() {
  // ----------- Frequency Detection -----------
  int value = analogRead(MIC_PIN);

  // Detect zero crossings
  if ((prevValue < midpoint && value >= midpoint)) {
    crossings++;
  }
  prevValue = value;

  // Calculate frequency every 100 ms
  if (micros() - startTime >= 100000) {
    frequency = (crossings / 2.0) * 10.0; // crossings per 100ms → Hz
    crossings = 0;
    startTime = micros();

    Serial.print("Approx Frequency: ");
    Serial.print(frequency);
    Serial.println(" Hz");

    // Detect ambulance siren
    if (frequency > AMBULANCE_FREQ_MIN && frequency < AMBULANCE_FREQ_MAX) {
      ambulanceDetected = true;
      ambulanceStartTime = millis(); // mark when detected
    } else {
      ambulanceDetected = false;
    }
  }