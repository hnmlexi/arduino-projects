/*
Motto: If it works, it works.
Made by hnmlexi, 2025
"Guter Pfusch ist kein Pfusch"
*/




#import <LiquidCrystal.h>

// LCD Initialize
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);


// Analog Stick
int xPin = A0;
// Stick Button
int buttonPin = 7;


// counter duh
int COUNTER = 0;


void setup() {
  Serial.begin(9600);
  Serial.println("Ready");
  Serial.println("Press '+' or '-' to intercept:");
  // Writes Text to Screen
  lcd.begin(16, 2);
  lcd.print("Times Stick");
  lcd.setCursor(0, 1);
  lcd.print("Pressed:0");

  pinMode(buttonPin, INPUT_PULLUP); // for analog stick idk what this does i stole this lol
  // LED Lights
  pinMode(10, OUTPUT);
  pinMode(9, OUTPUT);
}

void loop() {

  // ANALOG STICK
  int xValue = analogRead(xPin);   // Reads xAxis
  int button = digitalRead(buttonPin); // LOW = pressed


    //Serial overwrite for button version
  if (Serial.available() > 0) {
    char inChar = Serial.read();
    if (inChar == 0x2B) { // + 
      COUNTER++;
      delay(100);
    } else if (inChar == 0x2D){ // -
      COUNTER--;
      delay(100);
    } else{return;}
  }
  delay(100);
  // Prints number to Screen
  lcd.setCursor(8, 2);
  lcd.print("        ");
  lcd.setCursor(8, 2);
  lcd.print(COUNTER);

  if (button == LOW){
    if (xValue < 100){ // Counts up if xAxis is less than 100
      COUNTER++; 
      //LEDs on if pressed
      digitalWrite(9, HIGH);
      delay(100);
      digitalWrite(9, LOW);
    } else if (xValue > 1000){ // Counts down if xAxis is more than 1000
      COUNTER--;
      //LEDs on if pressed
      digitalWrite(10, HIGH);
      delay(100);
      digitalWrite(10, LOW);
    }
  } else{return;}
  delay(100);
  // Prints number to Screen
  lcd.setCursor(8, 2);
  lcd.print("        ");
  lcd.setCursor(8, 2);
  lcd.print(COUNTER);
}
