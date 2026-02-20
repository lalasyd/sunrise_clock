#include <Keypad.h>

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

void setup() {
  Serial.begin(9600);
  Serial.println("Keypad Ready");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.print("Pressed: ");
    Serial.println(key);
  }
}