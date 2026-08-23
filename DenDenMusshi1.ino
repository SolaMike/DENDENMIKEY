#include <DFRobotDFPlayerMini.h>  //Library useful for controling the DFPlayer

// Modem power pins
//Defines which phsyical pins on the LILYGO controll the cellular modem
#define BOARD_POWERON_PIN 12
#define BOARD_PWRKEY_PIN  4
#define MODEM_RESET_PIN   5
#define MODEM_RESET_LEVEL HIGH
#define MODEM_TX_PIN 26
#define MODEM_RX_PIN 27

HardwareSerial modemSerial(1);

//DFPlayer on Serial2
HardwareSerial mySerial(2);
DFRobotDFPlayerMini myDFPlayer; //Creates the DFPLayer object that can send commands like play, stop, and loop

const int DFPLAYER_RX = 19;
const int DFPLAYER_TX = 18;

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

bool lastAnswerButtonState = HIGH;
bool lastHangupButtonState = HIGH;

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

void sendModemCommand(const char *command) {
  modemSerial.println(command);
  Serial.print("MODEM << ");
  Serial.println(command);
}

void checkModem() {
  static String modemBuffer = "";
  while (modemSerial.available()) {
    char c = modemSerial.read();

    // Show modem response
    Serial.write(c);

    // Build response line
    if (c == '\n') {
      modemBuffer.trim();
      //Incomming calls 
      if (modemBuffer == "RING") {
        if (!isAnswered) {
          //change the ringing state to true
          isRinging = true;

          //Lights are on
          digitalWrite(EYE_LEFT, HIGH);
          digitalWrite(EYE_RIGHT, HIGH);

          //plays ringtone
          myDFPlayer.loop(2);
          Serial.println();
          Serial.println(">>> INCOMING CALL <<<");
        }
      }

      //outgoing calls
      if (modemBuffer == "VOICE CALL: BEGIN") {
        //keeps ringing state changes answer state
        isRinging = false;
        isAnswered = true;

        //lights are on
        digitalWrite(EYE_LEFT, HIGH);
        digitalWrite(EYE_RIGHT, HIGH);
        Serial.println();
        Serial.println(">>> OUTGOING CALL ACTIVE <<<");
      }

      //call end
      if (modemBuffer == "NO CARRIER") {
        isRinging = false;
        isAnswered = false;
        myDFPlayer.stop();
        digitalWrite(EYE_LEFT, LOW);
        digitalWrite(EYE_RIGHT, LOW);
        Serial.println();
        Serial.println(">>> CALL ENDED <<<");
      }

      modemBuffer = "";
    }

    else if (c != '\r') {

      modemBuffer += c;

      if (modemBuffer.length() > 100) {
        modemBuffer = "";
      }
    }
  }
}

void handleButtons() {
  //Answer button
  if (digitalRead(BTN_ANSWER) == LOW) {
    if (isRinging && !isAnswered) {
      Serial.println(">>> ANSWER BUTTON PRESSED <<<");

      // Stop ringtone
      myDFPlayer.stop();

      // Play pickup sound
      myDFPlayer.play(1);

      // Answer cellular call
      sendModemCommand("ATA");
      delay(500);

      isRinging = false;
      isAnswered = true;

      // Eyes stay on during call
      digitalWrite(EYE_LEFT, HIGH);
      digitalWrite(EYE_RIGHT, HIGH);

      Serial.println(">>> CALL ANSWERED <<<");

      // Wait for button release
      while (digitalRead(BTN_ANSWER) == LOW) {
        delay(10);
      }
    }
  }

  //hang up button 
  if (digitalRead(BTN_HANGUP) == LOW) {
    if (isRinging || isAnswered) {
      Serial.println(">>> HANGUP BUTTON PRESSED <<<");

      // Tell modem to hang up
      sendModemCommand("AT+CHUP");
      delay(500);

      // Stop any DFPlayer sound
      myDFPlayer.stop();

      // Reset phone state
      isRinging = false;
      isAnswered = false;

      // Turn eyes off
      digitalWrite(EYE_LEFT, LOW);
      digitalWrite(EYE_RIGHT, LOW);

      Serial.println(">>> CALL TERMINATED <<<");
      // Wait for button release
      
      while (digitalRead(BTN_HANGUP) == LOW) {
        delay(10);
      }
    }
  }
}


//Runs when the LILYGO powers on.
//Tells which pins are sending signals out (OUTPUT) and which are waiting for signals (INPUT_PULLUP)
void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println();
  Serial.println("============================");
  Serial.println("      SNAIL PHONE START");
  Serial.println("============================");

  //start modem
  Serial.println("Starting modem...");
  startModem();
  delay(8000);

  //start modem serial
  modemSerial.begin(115200,SERIAL_8N1,MODEM_RX_PIN,MODEM_TX_PIN);
  delay(2000);
  Serial.println("Modem serial started.");

  //eye setup
  pinMode(EYE_LEFT, OUTPUT);
  pinMode(EYE_RIGHT, OUTPUT);
  digitalWrite(EYE_LEFT, LOW);
  digitalWrite(EYE_RIGHT, LOW);

  //button setup
  pinMode(BTN_ANSWER, INPUT_PULLUP);
  pinMode(BTN_HANGUP, INPUT_PULLUP);

  //start DFPlayer
  mySerial.begin(9600,SERIAL_8N1,DFPLAYER_RX,DFPLAYER_TX);
  delay(1000);

  //Attempts to start comm with the DFPlayer over the serial connection
  //true if successful false otherwise
  if (myDFPlayer.begin(mySerial)) {
    Serial.println("DFPlayer connected!");
    myDFPlayer.volume(25);
  }
  else {
    Serial.println("DFPlayer NOT detected.");
  }

  //test modem
  sendModemCommand("AT");
  delay(500);

  //ready
  Serial.println();
  Serial.println("============================");
  Serial.println("SNAIL PHONE READY");
  Serial.println("============================");
  Serial.println("Waiting for incoming calls...");
}


void loop() {
  // Modem to Serial Monitor
  checkModem();

  // Serial Monitor to Modem
  while (Serial.available()) {
    char c = Serial.read();
    modemSerial.write(c);
  }
  // Buttons
  handleButtons();
  delay(20);
}