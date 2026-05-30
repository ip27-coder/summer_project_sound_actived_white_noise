const int MIC_PIN = A0;             // Input pin from sound sensor
const int SPEAKER_PIN = 9;          // Output pin to your amplifier / speaker
const int SOUND_THRESHOLD = 600;    // Adjust this to match your room volume

const unsigned long RUN_TIME = 15ULL * 60ULL * 1000ULL; // 15 mins in milliseconds
unsigned long startTime = 0;
bool isTimerActive = false;

// 32-bit registers used for the Linear Feedback Shift Register (LFSR) noise algorithm
unsigned long int noiseRegister = 0x12345678; 

void setup() {
  pinMode(MIC_PIN, INPUT);
  pinMode(SPEAKER_PIN, OUTPUT);
}

void loop() {
  int currentVolume = analogRead(MIC_PIN);
  unsigned long currentTime = millis();

  // Trigger: Room is too loud, start the 15-minute clock
  if (currentVolume > SOUND_THRESHOLD && !isTimerActive) {
    isTimerActive = true;
    startTime = currentTime;
  }

  // Shutoff: 15 minutes have passed, kill the timer
  if (isTimerActive && (currentTime - startTime >= RUN_TIME)) {
    isTimerActive = false;
    digitalWrite(SPEAKER_PIN, LOW); // Force speaker to turn off completely
  }

  // AUDIO GENERATION BLOCK
  // If the timer is running, generate the white noise math on the fly
  if (isTimerActive) {
    generateWhiteNoise(); 
  }
}

// Bitwise shift-register algorithm to output a pseudo-random audio frequency stream
void generateWhiteNoise() {
  unsigned long int bitOut;
  
  // Tap specific bits of our 32-bit register using bitwise XOR operations
  bitOut = ((noiseRegister >> 31) ^ (noiseRegister >> 29) ^ (noiseRegister >> 25) ^ (noiseRegister >> 24)) & 1;
  
  // Shift the entire binary chain left and inject the new bit into the bottom slot
  noiseRegister = (noiseRegister << 1) | bitOut;
  
  // Write the resulting 1 or 0 (High or Low voltage) directly to the speaker pin
  digitalWrite(SPEAKER_PIN, noiseRegister & 1);
  
  // A tiny microsecond delay controls the tone or pitch of the white noise static
  delayMicroseconds(60); 
}
