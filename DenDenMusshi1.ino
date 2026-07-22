//#include <SoftwareSerial.h>     //Library useful to create 2nd serial connection on any digital pins
#include <DFRobotDFPlayerMini.h>  //Library useful for controling the DFPlayer

//Software serieal creates a connection on pins 5 and 6 which is the commuication channel between the Arduino and the DFPlayer
//SoftwareSerial mySerial(5, 6); // TX, RX
HardwareSerial mySerial(2);
DFRobotDFPlayerMini myDFPlayer; //Creates the DFPLayer object that can send commands like play, stop, and loop

//Variables for the circuit elements 
// The number corresponds to the pin on the Arduino 
const int EYE_LEFT = 18;
const int EYE_RIGHT = 19;
const int BTN_ANSWER = 4;
const int BTN_HANGUP = 5;

//State tracker: nothing rings or lights upless its true
bool isRinging = false;
//Tracks if there is an active call in progress
bool isAnswered = false;

//Runs when the Arduino powers on.
//Tells which pins are sending signals out (OUTPUT) and which are waiting for signals (INPUT_PULLUP)
void setup() {
  pinMode(EYE_LEFT, OUTPUT);
  pinMode(EYE_RIGHT, OUTPUT);
  pinMode(BTN_ANSWER, INPUT_PULLUP);
  pinMode(BTN_HANGUP, INPUT_PULLUP);

  //mySerial.begin(9600); //starts the serial connection at 9600 baud (speed the Ard and DFP talk to each other)
  mySerial.begin(9600, SERIAL_8N1, 16, 17); //Tells the esp32 RX is GPIO16 and TX is GPIO17
  myDFPlayer.begin(mySerial); //tells DFP to use serial conncection
  myDFPlayer.volume(25); // volume is set on a scale from 0-30 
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