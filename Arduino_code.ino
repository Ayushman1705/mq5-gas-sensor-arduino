// --- Pin setup ---
#define MQ5_AO    A0      // Analog output from MQ-5
#define RED_LED   2
#define GREEN_LED 3
#define BUZZER    4

// --- Threshold for gas detection (adjust as needed) ---
int gasThreshold = 600;   // try between 500–700 based on your ambient value

void setup() {
  Serial.begin(9600);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, HIGH);  // Start in SAFE state
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  int sensorValue = analogRead(MQ5_AO);
  float voltage = sensorValue * (5.0 / 1023.0);

  Serial.print("MQ5 Value: ");
  Serial.print(sensorValue);
  Serial.print("   Voltage: ");
  Serial.println(voltage, 2);

  if (sensorValue > gasThreshold) {
    // --- Gas detected ---
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 1000);     // buzzer ON
  } else {
    // --- Safe condition ---
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER);         // buzzer OFF
  }

  delay(500);
}
