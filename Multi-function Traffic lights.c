int buttonState = LOW;

const int RED_LIFETIME = 2000;
int redCountdown = RED_LIFETIME;
const int RED_PIN = 12;

const int ORANGE_LIFETIME = 500;
int orangeCountdown = ORANGE_LIFETIME;
const int ORANGE_PIN = 8;

const int GREEN_LIFETIME = 3000;
int greenCountdown = GREEN_LIFETIME;
const int GREEN_PIN = 4;

const int BUTTON_PIN = 2;

const int DELAY = 100;

const int SENSOR_PIN = 7;
const int ALERT_PIN = 6;
int distance = 0;

long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);  // Clear the trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  // Sets the trigger pin to HIGH state for 10 microseconds
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  // Reads the echo pin, and returns the sound wave travel time in microseconds
  return pulseIn(echoPin, HIGH);
}

void resetCountdown() {
  redCountdown = RED_LIFETIME;
  orangeCountdown = ORANGE_LIFETIME;
  greenCountdown = GREEN_LIFETIME;
  buttonState = LOW;
}

void setup()
{
  pinMode(BUTTON_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  
  pinMode(RED_PIN, OUTPUT);  
  pinMode(ORANGE_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  
  pinMode(SENSOR_PIN, INPUT);  
  pinMode(ALERT_PIN, OUTPUT);
}

void loop()
{
  if (redCountdown > 0) {
    // RED on
    digitalWrite(RED_PIN, HIGH);
    redCountdown -= DELAY;
    delay(DELAY);
  }
  else if (orangeCountdown > 0) {
    // RED off, ORANGE on
    digitalWrite(RED_PIN, LOW);
    digitalWrite(ORANGE_PIN, HIGH);
    orangeCountdown -= DELAY;
    delay(DELAY);
    if (orangeCountdown == 0 && buttonState == HIGH) {
      // reset BUTTON & BUILTIN_LED
      buttonState = LOW;
      digitalWrite(LED_BUILTIN, LOW);
      // ORANGE off
      digitalWrite(ORANGE_PIN, LOW);
      // start new cylce
      resetCountdown();
    }
  }
  else if (greenCountdown > 0) {
    // Check if BUTTON is pressed
    buttonState = digitalRead(BUTTON_PIN);
    if (buttonState == HIGH) {
      // ORANGE on then RED on (reset Countdown)
      orangeCountdown = ORANGE_LIFETIME;
      digitalWrite(ORANGE_PIN, HIGH);
      digitalWrite(LED_BUILTIN, HIGH);
    }
    // normal flow, ORANGE off, GREEN on
    digitalWrite(ORANGE_PIN, LOW);
    digitalWrite(GREEN_PIN, HIGH);
    greenCountdown -= DELAY;
    delay(DELAY);
  }
  else {
    digitalWrite(GREEN_PIN, LOW);
    // Complete full cycle, reset countdown
    resetCountdown();
  }
  
  // measure the ping time in cm
  distance = 0.01723 * readUltrasonicDistance(7, 7);
  if (distance < 90) {
    digitalWrite(ALERT_PIN, HIGH);
  } else {
    digitalWrite(ALERT_PIN, LOW);
  }
}