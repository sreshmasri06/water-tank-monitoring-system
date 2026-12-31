// Water Tank Monitoring System - Arduino Uno + HC-SR04
const int TRIG = 9, ECHO = 10;
const int RED_LED = 2, YELLOW_LED = 3, GREEN_LED = 4, BUZZER = 5;

// Measure your own tank and change these (in cm)
const float EMPTY_DIST = 30.0; // sensor to tank bottom
const float FULL_DIST  = 5.0;  // sensor to water when full

float readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  if (t == 0) return -1;          // no echo
  return t * 0.0343 / 2;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  float d = readDistance();
  if (d < 0) {
    Serial.println("Sensor error");
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, LOW);
    delay(1000);
    return;
  }

  int level = constrain((EMPTY_DIST - d) * 100 / (EMPTY_DIST - FULL_DIST), 0, 100);

  digitalWrite(RED_LED, level <= 20);
  digitalWrite(YELLOW_LED, level > 20 && level < 90);
  digitalWrite(GREEN_LED, level >= 90);
  digitalWrite(BUZZER, level <= 20 || level >= 90); // low or full alert

  Serial.print("Water level: ");
  Serial.print(level);
  Serial.println("%");
  delay(1000);
}
