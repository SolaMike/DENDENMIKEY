//Variables for the circuit elements 
// The number corresponds to the pin on the Arduino 
const int EYE_LEFT = 9;
const int EYE_RIGHT = 10;
const int BUZZER = 8;
const int BTN_ANSWER = 2;
const int BTN_HANGUP = 3;

//State tracker: nothing rings or lights upless its true
bool isRinging = false;

// Arrays for the sound the buzzer will make 
//Tone: frequency numbers
//Durations: length in milliseconds 
int tones[] = {800, 600, 800, 600};
int durations[] = {200, 200, 200, 400};

//Runs when the Arduino powers on.
//Tells which pins are sending signals out (OUTPUT) and which are waiting for signals (INPUT_PULLUP)
void setup() {
  pinMode(EYE_LEFT, OUTPUT);
  pinMode(EYE_RIGHT, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN_ANSWER, INPUT_PULLUP);
  pinMode(BTN_HANGUP, INPUT_PULLUP);
}

void loop() {
  //If the call/answer button is pressed (LOW), ring the phone
  if (digitalRead(BTN_ANSWER) == LOW) {
    isRinging = true;
    delay(200); // stops button bounce
  }
  // If the hangup button is pressed, stop the ringing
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
  //Turns on both light LEDS
  digitalWrite(EYE_LEFT, HIGH);
  digitalWrite(EYE_RIGHT, HIGH);
  for (int i = 0; i < 4; i++) {
    if (digitalRead(BTN_HANGUP) == LOW) { // can hang up mid-ring
      isRinging = false;
      stopSnail();
      return;
    }
    //Plays the tone
    tone(BUZZER, tones[i], durations[i]);
    delay(durations[i] + 50);
  }
  //after all for notes plays, there is a 600ms delay before the next cycle
  noTone(BUZZER);
  delay(600); // pause between rings
}

//Turns off LEDS and buzzer
void stopSnail() {
  digitalWrite(EYE_LEFT, LOW);
  digitalWrite(EYE_RIGHT, LOW);
  noTone(BUZZER);
}
