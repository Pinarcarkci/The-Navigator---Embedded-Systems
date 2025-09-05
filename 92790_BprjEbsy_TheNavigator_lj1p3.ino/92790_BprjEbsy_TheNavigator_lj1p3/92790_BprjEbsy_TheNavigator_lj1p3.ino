#include <Wire.h> // Nodig voor I2C-apparaten (LCD)
#include <LiquidCrystal_I2C.h>
#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"


ArduinoLEDMatrix matrix; //omdat we de LED-matrix moeten kunnen besturen via een object.
LiquidCrystal_I2C lcd(0x27, 20, 4);  


const int buttonPin = 2;
const int vrx = A0;
const int vry = A1;


bool lcdActive = false;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); //interne weerstand

  lcd.init(); 
  lcd.backlight(); 

  matrix.begin(); 
  Serial.begin(9600);

  showStartMessage();
}

void loop() {
  if (!lcdActive && digitalRead(buttonPin) == LOW) {
    lcdActive = true; 
    lcd.clear();
  }

  if (lcdActive) {
    showJoystickDirection();
    delay(300);
  }
}


void showStartMessage() {
  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  matrix.textScrollSpeed(150); 
  matrix.textFont(Font_5x7); 
  matrix.beginText(0, 1, 0xFFFFFF); 
  matrix.println("790 - Pinar - BP03");
  matrix.endText(SCROLL_LEFT);
  matrix.endDraw();
  delay(4000);
}


void showJoystickDirection() {
  int xVal = analogRead(vrx);
  int yVal = analogRead(vry);

  int deadZone = 100; //om kleine bewegingen te negeren
// Als de waarde groter is dan 612, dan beweegt de joystick echt
  lcd.setCursor(0, 0); 
  lcd.print("                ");  
  lcd.setCursor(0, 0);


//map(waarde, oudMin, oudMax, nieuwMin, nieuwMax);
  // X 
  if (xVal > 512 + deadZone) {
    int percent = map(xVal, 512 + deadZone, 1023, 0, 100); 
    lcd.print("RIGHT - ");
    lcd.print(percent);
    lcd.print("%");
  }
  else if (xVal < 512 - deadZone) {
    int percent = map(xVal, 0, 512 - deadZone, 100, 0);
    lcd.print("LEFT  - ");
    lcd.print(percent);
    lcd.print("%");
  }
  // Y 
  else if (yVal > 512 + deadZone) {
    int percent = map(yVal, 512 + deadZone, 1023, 0, 100);
    lcd.print("DOWN  - ");
    lcd.print(percent);
    lcd.print("%");
  }
  else if (yVal < 512 - deadZone) {
    int percent = map(yVal, 0, 512 - deadZone, 100, 0);
    lcd.print("UP    - ");
    lcd.print(percent);
    lcd.print("%");
  }
  else {
    lcd.print("CENTER");
  }


 
}
