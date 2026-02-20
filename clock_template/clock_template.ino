#include <Wire.h>
#include <DS3231.h>

DS3231 myRTC;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin();
  delay(500);
  myRTC.setYear(26);
  myRTC.setMonth(2);
  myRTC.setDate(19);
  myRTC.setHour(4);
  myRTC.setMinute(32);
  myRTC.setSecond(1);
  Serial.println("Nano Ready");
}

void loop() {
  delay(1000);
  bool h12;
  bool PM;
  Serial.print(myRTC.getHour(h12,PM));
  Serial.print(":");
  Serial.print(myRTC.getMinute());
  Serial.print(":");
  Serial.println(myRTC.getSecond());
}
