#include <Arduino.h>

const int ledPins[4] = {16, 17, 18, 19};
const int buttonPins[4] = {25, 26, 27, 32};
const int buzzerPin = 23;
const int freqArray[4] = {320, 420, 520, 620};
const int seqSize = 20; // define how many seq or "rounds" for our game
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
        tone(buzzerPin, freqArray[i]); // turn on the tone for the same index as the led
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
  noTone(buzzerPin);  // turn off the noise
  delay(50);
  // turn the led off

  return found; // then return the found value
}

void gameOver() {
  // game over seq is 
  // go through the lights and flash them all 
  for (int i = 0; i < 4; i++)
  {
    playColour(i);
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
    Serial.print(sequence[i]);
  }

  // display the colour
  //  round 1 is counter 0 as its first index
  // round loop
  
  for (int counter = 1; counter < seqSize + 1; counter++)
  {
    delay(800); // add a delay between the rounds at the start
    // show looop
    Serial.printf("Round: %d \n", counter);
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
        gameOver();
        error = 1; 
        return;
      }
    }
  }
}


// round counter
//  for (int counter = 1; counter < seqSize; counter++) {
//    //we are now in the round
//    //display the round
//    //error detected = 1
//    // error not detected = 0
//    // do a check to see if
//    //check if we havent had a error yet
//    if (error == 0) {
//      // plpay the round, round will increment the seq
//      // this doesnt make sense
//      int round += sequence[counter];
//      playColour(round); // play the colour and then play the wait for press
//      int foundValue = waitForPress();
//      if (foundValue == playColour) { // if they match continue to the next light to flash
//        continue;
//      }
//      else { // if they didnt match set the error to 1
//        error = 1;
//      }
//    }
//    else if(error == 1) { // if we have a error detetcted trigger the error seq
//      //play the game over seq
//    }
//  }

/*
// show for each slot from 0 up to the end of the seq then do a call
repeat each slot from 0 up to the seq its currently on
get a press with the button press funciton / wait fore press func
if it doesnt match
  trigger error seq

*/

// go through every value

// then we need a way to play rounds so the current colour, or val
// light the led and buzzer through the seqm since its a vlaue of 0-3 that corresponds to the led array
// wait for user input
// check every press if the user input is what is expected

/*player repeats
for each colour in thee seq do something
if it s wrong end the seq and show the end game / wrong seq
how do u know if they are all right do a check wiht the seq array

have a array that shows the random numbers from 1 -4 (our leds) then store it in a array up to 20
values then once we reach the end of the 20 values break out and show you won i.e. print to terminal
and led seqtinatilly quick light up for complete

*/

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

  /*   sequence[0] = 1;
    sequence[1] = 2;
    sequence[2] = 3;
    counter = 3;
    for (int i = 0; i < counter; i++)
    {
      int playedColourButton = sequence[i];
      playColour(sequence[i]);
      int userInput = waitForPress();
      Serial.println(userInput);
      if (userInput == playedColourButton)
      {
        // check if the played oclour seq matchs the wait for press option
        // then press the next
        Serial.println("Correct");
      }
      else
      {
        // so if they dont match we need to break out of the loop
        Serial.println("Wrong");
      }

      delay(500);
    } */
}


void loop()
{
  // get user input to start 
  Serial.println("Press a button to start!");
  int startPress = waitForPress();
  if (startPress >= 0) {
    gameLoop();
  }
  // ask the user for a input then go into game loop
  // if they make a error break out of game loop 
  // play game over
  //start again ask user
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
