//RGB LED Pins
#define RED_PIN 15
#define GREEN_PIN  2
#define BLUE_PIN 0

//Button Pins
#define BTN_COLOR 32
#define BTN_SPEED 33


//RGB Color 
//{R, G, B}
typedef struct rgb {
  int r;
  int g;
  int b;
} RGB_Colors;

RGB_Colors colors[] = {
  {HIGH, HIGH, HIGH}, //White
  {HIGH, LOW,  LOW }, //Red
  {HIGH, HIGH, LOW }, //Yellow
  {LOW,  HIGH, HIGH}, //Cyan
  {HIGH, LOW,  HIGH}, //Magenta
  {LOW,  LOW,  HIGH}, //Blue
  {LOW,  HIGH, LOW }, //Green
  {LOW,  LOW,  LOW }  //Off
};

int rgbColorIndex = 0;

//Color Button State
int colorButtonState;
int lastColorButtonState = LOW;

//Speed Button State
int speedButtonState;
int lastSpeedButtonsState = LOW;

//Button Debouncing
unsigned long lastDebounceTime_Color = 0;
unsigned long lastDebounceTime_Speed = 0;
const unsigned long debounceDelay = 50;

//LED Blinking
unsigned long prevMillis = 0;
int interval = 1000;

int blinkingState = LOW;
int lastBlinkingState = LOW;

void setup() {
  Serial.begin(115200);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  pinMode(BTN_COLOR, INPUT);
  pinMode(BTN_SPEED, INPUT);
}

void loop() {

  unsigned long currentMillis = millis();

  //Read button states
  bool colorButtonReading = digitalRead(BTN_COLOR);
  bool speedButtonReading = digitalRead(BTN_SPEED);

  //Color Button Debouncing
  if (colorButtonReading != lastColorButtonState) {
    lastDebounceTime_Color = millis();
  }

  if (currentMillis - lastDebounceTime_Color >= debounceDelay) {

    //Detect stable state change
    if (colorButtonReading != colorButtonState) {
      colorButtonState = colorButtonReading;

      if (colorButtonState == LOW) {
        rgbColorIndex++;

        Serial.print("Selected color index: ");
        Serial.println(rgbColorIndex);
      }
    }
  }

  lastColorButtonState = colorButtonReading;

  //Speed Button Debouncing
  if (speedButtonReading != lastSpeedButtonsState) {
    lastDebounceTime_Speed = millis();
  }

  if (currentMillis - lastDebounceTime_Speed >= debounceDelay) {

    //Detect stable state change
    if (speedButtonReading != speedButtonState) {
      speedButtonState = speedButtonReading;

      if (speedButtonState == LOW) {
        interval -= 100;

        Serial.print("Blink interval: ");
        Serial.println(interval);
      }
    }
  }

  lastSpeedButtonsState = speedButtonReading;


  //Color index not more than 8
  if (rgbColorIndex >= 8) {
    rgbColorIndex = 0;
  }

  //Reset blink speed after reaching minimum value
  if (interval <= 100) {
    interval = 1000;
  }

  //Blinking Logic
  if (currentMillis - prevMillis >= interval) {

    prevMillis = currentMillis;

    //Toggle LED state
    blinkingState = !blinkingState;

    //Detect state transition
    if (blinkingState != lastBlinkingState) {

      if (blinkingState == HIGH) {
        digitalWrite(RED_PIN,   colors[rgbColorIndex].r);
        digitalWrite(GREEN_PIN, colors[rgbColorIndex].g);
        digitalWrite(BLUE_PIN,  colors[rgbColorIndex].b);

      } else {
        digitalWrite(RED_PIN, LOW);
        digitalWrite(GREEN_PIN, LOW);
        digitalWrite(BLUE_PIN, LOW);
      }
    }
  }

  lastBlinkingState = blinkingState;
}
