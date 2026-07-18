const int EYE_LEFT = 9;
const int EYE_RIGHT = 10;
const int BUZZER = 8;
const int BTN_ANSWER = 2;
const int BTN_HANGUP = 3;

bool isRinging = false;

// Simple two-tone ringtone — tweak these frequencies to taste
int tones[] = {800, 600, 800, 600};
int durations[] = {200, 200, 200, 400};

void setup() {
  pinMode(EYE_LEFT, OUTPUT);
  pinMode(EYE_RIGHT, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN_ANSWER, INPUT_PULLUP);
  pinMode(BTN_HANGUP, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(BTN_ANSWER) == LOW) {
    isRinging = true;
    delay(200); // stops button bounce
  }
  if (digitalRead(BTN_HANGUP) == LOW) {
    isRinging = false;
    stopSnail();
    delay(200);
  }
  if (isRinging) {
    ringCycle();
  }
}

void ringCycle() {
  digitalWrite(EYE_LEFT, HIGH);
  digitalWrite(EYE_RIGHT, HIGH);
  for (int i = 0; i < 4; i++) {
    if (digitalRead(BTN_HANGUP) == LOW) { // can hang up mid-ring
      isRinging = false;
      stopSnail();
      return;
    }
    tone(BUZZER, tones[i], durations[i]);
    delay(durations[i] + 50);
  }
  noTone(BUZZER);
  delay(600); // pause between rings
}

void stopSnail() {
  digitalWrite(EYE_LEFT, LOW);
  digitalWrite(EYE_RIGHT, LOW);
  noTone(BUZZER);
}