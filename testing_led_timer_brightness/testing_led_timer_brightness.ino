const int ledPin = 10;
unsigned long startTime = 0;

float brightness = 0;
float fadeAmount = 0.1;
int maxBrightness = 255;
unsigned long totalFadeTime = 1*pow(10,2);

unsigned long previousMillis = 0;
const long interval = 1000;

void setup() {
  // put your setup code here, to run once:
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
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

