#include <DFRobotDFPlayerMini.h>  //Library useful for controling the DFPlayer

// Modem power pins
//Defines which phsyical pins on the LILYGO controll the cellular modem
#define BOARD_POWERON_PIN 12
#define BOARD_PWRKEY_PIN  4
#define MODEM_RESET_PIN   5
#define MODEM_RESET_LEVEL HIGH

//DFPlayer on Serial2
HardwareSerial mySerial(2);
DFRobotDFPlayerMini myDFPlayer; //Creates the DFPLayer object that can send commands like play, stop, and loop

//Variables for the circuit elements 
// The number corresponds to the pin on the LILYGO
const int EYE_LEFT    = 32;
const int EYE_RIGHT   = 22;
const int BTN_ANSWER  = 21;
const int BTN_HANGUP  = 23;
const int MIC_PIN     = 34;

//State tracker: nothing rings or lights upless its true
bool isRinging = false;
//Tracks if there is an active call in progress
bool isAnswered = false;

void startModem() {
  //sets pin 12 as the output and pulls it HIGH which switches on the modem board
  pinMode(BOARD_POWERON_PIN, OUTPUT);
  digitalWrite(BOARD_POWERON_PIN, HIGH);
  pinMode(MODEM_RESET_PIN, OUTPUT);
  //Pulls the reset pin low to begin the reset sequence
  digitalWrite(MODEM_RESET_PIN, !MODEM_RESET_LEVEL);
  delay(100);
  //pulls reset HIGH, triggers actual reset
  digitalWrite(MODEM_RESET_PIN, MODEM_RESET_LEVEL);
  delay(2600);
  //pulls reset low completing the reset sequence
  digitalWrite(MODEM_RESET_PIN, !MODEM_RESET_LEVEL);
  //essentially functions as though it is pressing and releasing the modems power button programmatically
  pinMode(BOARD_PWRKEY_PIN, OUTPUT);
  digitalWrite(BOARD_PWRKEY_PIN, LOW);
  delay(100);
  digitalWrite(BOARD_PWRKEY_PIN, HIGH);
  delay(100);
  digitalWrite(BOARD_PWRKEY_PIN, LOW);
}

//Runs when the LILYGO powers on.
//Tells which pins are sending signals out (OUTPUT) and which are waiting for signals (INPUT_PULLUP)
void setup() {
  Serial.begin(115200);

  // Start modem
  startModem();
  delay(3000);

  pinMode(EYE_LEFT, OUTPUT);
  pinMode(EYE_RIGHT, OUTPUT);
  pinMode(BTN_ANSWER, INPUT_PULLUP);
  pinMode(BTN_HANGUP, INPUT_PULLUP);

  mySerial.begin(9600, SERIAL_8N1, 19, 18); //Tells the esp32 RX is GPIO19 and TX is GPIO18
  delay(1000);
  //Attempts to start comm with the DFPlayer over the serial connection
  //true if successful false otherwise
  if (myDFPlayer.begin(mySerial)) {
    Serial.println("DFPlayer connected!");
    myDFPlayer.volume(25);
  } else {
    Serial.println("DFPlayer NOT detected.");
  }

  Serial.println("Snail ready!");
}

void loop() {
  //If the answer button is pressed and it was not ringing before/answered
  if (digitalRead(BTN_ANSWER) == LOW && !isRinging && !isAnswered) {
    isRinging = true; //starts ringing
    isAnswered = false; //not answered
    myDFPlayer.loop(2); // loop 0001.mp3 ringtone
    //Lights up the LEDS
    digitalWrite(EYE_LEFT, HIGH);
    digitalWrite(EYE_RIGHT, HIGH);
    delay(200);
  }
  //When the hang up button has been pressed but the call had not been answered yet
  if (digitalRead(BTN_HANGUP) == LOW && isRinging && !isAnswered) {
    isAnswered = true;  // answers the call
    isRinging = false;  // stops the ringing
    myDFPlayer.stop();  //stops playing the ring tone
    myDFPlayer.play(1); // play 0002.mp3 pickup sound once
    delay(200);
  }
  // When the hang up button is pressed while the call is active
  if (digitalRead(BTN_HANGUP) == LOW && isAnswered) {
    //Turn everything of lol
    isAnswered = false;
    myDFPlayer.stop();
    digitalWrite(EYE_LEFT, LOW);
    digitalWrite(EYE_RIGHT, LOW);
    delay(200);
  }
}