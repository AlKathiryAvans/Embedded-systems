

//RGB LED 
const int RED_PIN = 15;
const int GREEN_PIN = 2;
const int BLUE_PIN = 0;

//Potentiometer 
const int POT_HUE = 27;
const int POT_BRIGHTNESS = 14;

//PWM
const int PWM_FREQ = 5000;    
const int PWM_RESOLUTION = 8; /

int potHueValue = 0;
int potBrightnessValue = 0;

//RGB values
int redValue = 0;
int greenValue = 0;
int blueValue = 0;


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

  r = (r1 + m);
  g = (g1 + m);
  b = (b1 + m);
}

void setup() {

  Serial.begin(115200);
  delay(1000);

  ledcAttach(RED_PIN, PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(GREEN_PIN, PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(BLUE_PIN, PWM_FREQ, PWM_RESOLUTION);
}


void loop() {

  //ADC range = 0 - 4095
  potHueValue = analogRead(POT_HUE);
  potBrightnessValue = analogRead(POT_BRIGHTNESS);

  //Convert potentiometer values
  //Hue range: 0 - 360
  float hue = map(potHueValue, 0, 4095, 0, 360);

  // Brightness range: 0 - 255
  int brightness = map(potBrightnessValue, 0, 4095, 0, 255);


  hueToRGB(hue, brightness, redValue, greenValue, blueValue);


  ledcWrite(RED_PIN, redValue);
  ledcWrite(GREEN_PIN, greenValue);
  ledcWrite(BLUE_PIN, blueValue);


  delay(200);
}
