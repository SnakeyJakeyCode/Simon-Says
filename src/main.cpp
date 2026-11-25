#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HEIGHT, &Wire, OLED_RESET);


const int ledPins[4] = {16, 17, 18, 19};
const int buttonPins[4] = {25, 26, 27, 32};
const int buzzerPin = 23;
const int freqArray[4] = {320, 420, 520, 620};
const int gameOverTone = 200;
const int gameWinTone = 580;
const int seqSize = 2; // define how many seq or "rounds" for our game
int counter = 0;
int sequence[seqSize] = {}; // to hold the seq of numbers

void playColour(int c)
{
  // take the colour indexm play tone, , wait turn off
  digitalWrite(ledPins[c], HIGH); // turn on led
  tone(buzzerPin, freqArray[c]);  // and buzzer
  delay(500);                     // 0.5 sec
  digitalWrite(ledPins[c], LOW);  // then turn off
  noTone(buzzerPin);              // turn off tone
  delay(300);
}

int waitForPress()
{
  int found = -1; // set the button press as -1

  while (found == -1) // button isnt prssed we neeed to play the seq
  {

    for (int i = 0; i < 4; i++)
    {
      bool pressed = digitalRead(buttonPins[i]) == LOW; // low when pressed
      if (pressed)
      {
        digitalWrite(ledPins[i], HIGH); // turn the led on
        tone(buzzerPin, freqArray[i]);  // turn on the tone for the same index as the led
        found = i;
      }
    }
  }
  delay(50); // add a delay for when a button is pressed
  // i.e. before button is released and do a check wait a sec for it to settle
  // before setting the button pin to found
  while (digitalRead(buttonPins[found]) == LOW)
  { // while the button is held down
    digitalWrite(ledPins[found], HIGH);
    // wait until its released?
    //  lol all lines underneath are redudent casue it will be high anyway so it breaks
    //  keep it held
    // if (digitalRead(buttonPins[found]) == HIGH) { // then once button is released
    //  its released
    // break; // break from while
    //}
  }
  // add some delay for the switch bouncing so it doesnt detect the same button pressed
  digitalWrite(ledPins[found], LOW);
  noTone(buzzerPin); // turn off the noise
  delay(50);
  // turn the led off

  return found; // then return the found value
}
void gameWin() {
  int ledArrayValues = 4;  // number of leds to go through
  int numberOfTimesToShow = 3; // how many tiumes to do the flashing

  Serial.printf("YOU WON!");
  display.clearDisplay();
  display.setCursor(0,0);
  display.print("YOU WON!!!\n\nYour score is: ");
  display.print(seqSize);
  display.print("\n\nPress a button\nto play again!");
  display.display();

for (int i = 0; i < numberOfTimesToShow; i++) // total number of times
  {
    // want to flash it for 3 times so do another for loop
    // turn them on
    // then wait a few seconds while they off to turn them on again
    delay(400);
    tone(buzzerPin, gameWinTone);           // turn the buzzer on as well
    for (int y = 0; y < ledArrayValues; y++) // we want them to flash for 4 times
    {
      digitalWrite(ledPins[y], HIGH); // turn them all on
    }
    delay(400); // wait a few sec till we turn them off
    for (int j = 0; j < ledArrayValues; j++)
    {
      digitalWrite(ledPins[j], LOW); // then turn them all off
    }
    // then turn the buzzer off
    noTone(buzzerPin);
  }
  
  return;
}

void gameOver(int x)
{
  // takes a int for the rounds so we can show the score
  int numberOfTimesToShow = 3; // number of time to show the leds flicker
  int ledArrayValues = 4;      // depending on the size of array for the leds go through them
  // game over seq is
  // flash all the lights at the same time

  Serial.printf("Your score is: %d Good Job! \n ", x);
  display.clearDisplay();
  display.setCursor(0,0);
  display.print("GAME OVER\n\nYour score is: ");
  display.print(x);
  display.print("\n\nPress a button\nto play again!");
  display.display();

  for (int i = 0; i < numberOfTimesToShow; i++) // total number of times
  {
    // want to flash it for 3 times so do another for loop
    // turn them on
    // then wait a few seconds while they off to turn them on again
    delay(400);
    tone(buzzerPin, gameOverTone);           // turn the buzzer on as well
    for (int y = 0; y < ledArrayValues; y++) // we want them to flash for 4 times
    {
      digitalWrite(ledPins[y], HIGH); // turn them all on
    }
    delay(400); // wait a few sec till we turn them off
    for (int j = 0; j < ledArrayValues; j++)
    {
      digitalWrite(ledPins[j], LOW); // then turn them all off
    }
    // then turn the buzzer off
    noTone(buzzerPin);
  }
}

void gameLoop()
{
  int error = 0;
  // need tasks , one is show the colour on the seq
  //  then the other taks is to get the player to repeat it
  /*
  for each colour in the show seq do something
  */
  // load a random value into the seq
  // start the round so new random numbers in seq
  for (int i = 0; i < seqSize; i++) // new ranodm seq of 20 values
  {
    sequence[i] = random(0, 4);
    // Serial.print(sequence[i]);
  }

  // display the colour
  //  round 1 is counter 0 as its first index
  // round loop

  for (int counter = 1; counter < seqSize + 1; counter++)
  {
    delay(800); // add a delay between the rounds at the start
    // show looop
    Serial.printf("Round: %d \n", counter);
    display.setCursor(0,0);
    display.clearDisplay();
    display.print("Round: "); // for the oled screen round display 
    display.print(counter);
    display.display();

    for (int k = 0; k < counter; k++)
    {
      // as we increment k, we go up in our seq
      int roundColour = sequence[k];
      // then we play that colour
      playColour(roundColour);
      // show the whole seq then wait for the press after the whole seq is displayed
    }
    // now do a press looop
    // after we show the colours
    for (int j = 0; j < counter; j++)
    {
      // then we call wait for press function
      // this will increment also up to the round we on
      // show the correct amount of colours
      int foundPress = waitForPress();

      Serial.printf("what was pressed: %d\n", foundPress);
      Serial.printf("Expected: %d\n", sequence[j]);

      if (foundPress == sequence[j])
      {
        Serial.printf("Correct match!\n");
      }
      else
      {
        Serial.printf("Wrong press!\n");
        display.clearDisplay();
        display.setCursor(0,0);
        display.print("Wrong Press!");
        display.display(); 

        // when we call the game over pass the score value in

        int scoreValue = counter - 1; // we minus one cause the round counter is intialised as 1, and they
        // and they didnt fail on 5th round, they completed the 4th round.
        gameOver(scoreValue); // show the completed rounds
        error = 1;
        return;
      }
    }
    // show the user that they got the correct match
    display.clearDisplay();
    display.setCursor(0,0);
    display.print("Correct Match!");
    display.display();
  }
  gameWin(); //call thegame win function once we reach the ends of the round and break out of the loop
}

void setup()
{
  // main board initalisation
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

  // OLED Screen setup 
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // halt if screen isnt found 
  }

  display.clearDisplay(); // clears the buffer 

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  //display.setRotation(2);
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("Press a button\nto start!");
  display.display();
}

void loop()
{
  // get user input to start
  Serial.println("Press a button to start!");
  int startPress = waitForPress();
  if (startPress >= 0 && startPress < 4)
  {
    gameLoop();
  }

  // ask the user for a input then go into game loop
  // if they make a error break out of game loop
  // play game over
  // start again ask user
}

// need to wait for press

// return an int on what the button was pressed
// keep looping antil we find a buttpon pressed
// check each of the buttons if one is prssed rememeber the index
// wiat until its released
// then reutrn the index

// general loop
// for each of the 4 colours
// if its button is pressed
//  light the led and start the note
// tone(buttonPin[1],440);
// if no button presesed at all
//  stop the note
