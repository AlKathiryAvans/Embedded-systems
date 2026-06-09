#include <LiquidCrystal_I2C.h>
#include <stdio.h>

//LCD 
LiquidCrystal_I2C lcd(0x20, 16, 2);
char line1[17];
char line2[17];

//RGB LED 
#define RED_PIN 6
#define GREEN_PIN 9
#define BLUE_PIN 10

//Potentiometers
#define POT_HUE  A0
#define POT_BRIGHTNESS A2

//RGB values
int redValue = 0;
int greenValue = 0;
int blueValue = 0;

//Convert HSV to RGB
void hueToRGB(float hue, int brightness, int &r, int &g, int &b) {

  float saturation = 1.0;

  float c = brightness * saturation;
  float x = c * (1 - abs(fmod(hue / 60.0, 2) - 1));
  float m = brightness - c;

  float r1, g1, b1;

  if (hue < 60) {
    r1 = c; g1 = x; b1 = 0;
  }
  else if (hue < 120) {
    r1 = x; g1 = c; b1 = 0;
  }
  else if (hue < 180) {
    r1 = 0; g1 = c; b1 = x;
  }
  else if (hue < 240) {
    r1 = 0; g1 = x; b1 = c;
  }
  else if (hue < 300) {
    r1 = x; g1 = 0; b1 = c;
  }
  else {
    r1 = c; g1 = 0; b1 = x;
  }

  r = r1 + m;
  g = g1 + m;
  b = b1 + m;
}

//Timing
unsigned long prevMillisLED = 0;
unsigned long prevMillisLCD = 0;

int LED_interval = 20;
int LCD_interval = 150;

void setup() {

  lcd.init();
  lcd.clear();
  lcd.backlight();

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void loop() {

  unsigned long currentMillis = millis();

  int potHueValue = analogRead(POT_HUE);
  int potBrightnessValue = analogRead(POT_BRIGHTNESS);

  //LED task
  if (currentMillis - prevMillisLED >= LED_interval) {

    prevMillisLED = currentMillis;

    //Map values
    float hue = map(potHueValue, 0, 1023, 0, 360);
    int brightness = map(potBrightnessValue, 0, 1023, 0, 255);

    hueToRGB(hue, brightness, redValue, greenValue, blueValue);

    //PWM 
    analogWrite(RED_PIN, redValue);
    analogWrite(GREEN_PIN, greenValue);
    analogWrite(BLUE_PIN, blueValue);
  }

  // LCD task
  if (currentMillis - prevMillisLCD >= LCD_interval) {

    prevMillisLCD = currentMillis;

    // Display potentiometer values in decimal and hexadecimal format
    sprintf(line1, "P1:%4d %4X", potHueValue, potHueValue);
    sprintf(line2, "P2:%4d %4X", potBrightnessValue, potBrightnessValue);

    lcd.setCursor(2, 0);
    lcd.print(line1);

    lcd.setCursor(2, 1);
    lcd.print(line2);
  }
}