#include <Arduino.h>

const int ledPins[4] = {16, 17, 18, 19};
const int buttonPins[4] = {25, 26, 27, 32};
const int buzzerPin = 23;
const int freqArray[4] = {320, 420, 520, 620};
int counter = 0;
int sequence[20] = {}; // to hold the seq of numbers

void playColour(int c)
{
  // take the colour indexm play tone, , wait turn off
  digitalWrite(ledPins[c], HIGH); // turn on led
  tone(buzzerPin, freqArray[c]);  // and buzzer
  delay(500);                     // 0.5 sec
  digitalWrite(ledPins[c], LOW);  // then turn off
  noTone(buzzerPin);              // turn off tone
}

void setup()
{
  Serial.begin(115200);
  for (int i = 0; i < 4; i++)
  {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  // all LEDs on for 1 second at startup
  for (int i = 0; i < 4; i++)
    digitalWrite(ledPins[i], HIGH);
  delay(1000);
  for (int i = 0; i < 4; i++)
    digitalWrite(ledPins[i], LOW);

  // declare the buzzerPin
  pinMode(buzzerPin, OUTPUT);

  sequence[0] = 1;
  sequence[1] = 1;
  sequence[2] = 1;
  counter = 3;
  for (int i = 0; i < counter; i++)
  {
    playColour(sequence[i]);
    delay(10);
  }
}

void loop()
{
  bool anyButtonPressed = false;
  for (int i = 0; i < 4; i++)
  {
    bool pressed = digitalRead(buttonPins[i]) == LOW;
    if (pressed == true)
    {
      anyButtonPressed = true;
      tone(buzzerPin, freqArray[i]);
    }
    digitalWrite(ledPins[i], pressed);
    if (pressed)
      Serial.println(i);
  }
  if (anyButtonPressed == false)
  {
    noTone(buzzerPin);
    Serial.println("No tone");
  }
  delay(10);
}

// need to wait for press
int waitForPress()
{
  int found = -1;

  while (found == -1)
  {
    for (int i = 0; i)
  }
}
// return an int on what the button was pressed
// keep looping antil we find a buttpon pressed
// check each of the buttons if one is prssed rememeber the index
// wiat until its released
// then reutrn the index

void gameLoop()
{
  while
    sequence < maxValue                               // this is the max of our seq 20
                   digitalRead(buttonPins[i] == LOW); // need to read  the user pin
                                                      // then call the playcolour funciton and iterator and what for the user input
                                                      // wait for the presss to occur then wait for the release
}

// general loop
// for each of the 4 colours
// if its button is pressed
//  light the led and start the note
// tone(buttonPin[1],440);
// if no button presesed at all
//  stop the note
