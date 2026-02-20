//Clock variables
#include <Wire.h>
#include <DS3231.h>
#include <Keypad.h>

DS3231 myRTC;

//LED variables
const int ledPin = 10;
unsigned long startTime = 0;

float brightness = 0;
float fadeAmount = 1;
int maxBrightness = 255;
unsigned long totalFadeTime = 1*pow(10,2);

unsigned long previousMillis = 0;
const long interval = 1000;

//Keypad variables
const byte ROWS = 4;
const byte COLS = 4;

// Key layout
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Because you connected left → right D9 to D2:
byte rowPins[ROWS] = {9, 8, 7, 6};   // First 4 pins
byte colPins[COLS] = {5, 4, 3, 2};   // Last 4 pins

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String inputBuffer = "";
bool recording = false;
int keypadTime = 0;

//set up

void setup(){
  //begin thing i dont understand but needs to 9600
  Serial.begin(9600);

  //set up LED pin 
  pinMode(ledPin, OUTPUT);

  //initialize clock
  Wire.begin();
  delay(500);
  Serial.println("Nano Ready");
}

void triggerLED() {
  unsigned long currentMillis = millis();  

  if(currentMillis - previousMillis >= interval){
    unsigned long elapsedTime = millis() - startTime;
    previousMillis = currentMillis;
    analogWrite(ledPin, brightness);
    brightness += fadeAmount;
    if(brightness >= maxBrightness){
      brightness = 0;
    }
  }
}

void loop(){
  //first get the time: 
  bool h12;
  bool PM;
  int currentTime = myRTC.getHour(h12,PM) * 100 + myRTC.getMinute();
  //register the keypad
  char key = keypad.getKey();
  if (key) { // a key was pressed
    if (key == '#') { 
      if (!recording) {
        // Start recording
        recording = true;
        inputBuffer = ""; // clear previous input
      } else {
        recording = false;
      }
    }else if (recording) {
      // store the key in the buffer
      inputBuffer += key;
    }
    }
  keypadTime = inputBuffer.toInt();  // "0700" -> 700
  //interuppt for 
  if (keypadTime == currentTime) {
  triggerLED();
  }

}

