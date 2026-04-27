#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const int buzzerPin = 10;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int mynum = 3; // only 3 buttons and LEDs 
const int ledPins[] = {11, 12, 13};
const int btnPins[] = {A0, A1, A2};  

enum State { MATH_QUIZ, MODE, PLAY, OVER };
State currentState = MATH_QUIZ;
int num1, num2, correctAnswer, score, highScore;
char mathOp; // operator for the quiz
String userMsg = "";

unsigned long gameStartTime = 0; // track game start time
const unsigned long gameDurationLimit = 9000; // total play time in ms (9 seconds)
int baseSpeed = 1500;

void setup() {

  randomSeed(analogRead(A3)); // for creating random numbers according to free pins 

  lcd.init();
  lcd.backlight();
 
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // initially no sound
 
  highScore = EEPROM.read(0); // our highest score
  if(highScore == 255) highScore = 0; // just to deal with impossibe case(We can change this according to line 30)

  for(int i = 0; i < mynum; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
    pinMode(btnPins[i], INPUT_PULLUP);// internal pull-up resistor
  }
 
  // Starting Sound
  beep(100); delay(100);
  beep(100); delay(100);
  beep(300);
 
  generateNewQuiz();
}

void loop() {
  char key = keypad.getKey();
  if (key) beep(50); // make sound every click

  switch (currentState) {
    case MATH_QUIZ: handleMath(key); break;
    case MODE:      handleMode(key); break;
    case PLAY:      playGame(); break;
    case OVER:      if(key) { generateNewQuiz(); currentState = MATH_QUIZ; } break;
  }
}

// make sound for a period of time 
void beep(int delayTime) {
  digitalWrite(buzzerPin, LOW);
  delay(delayTime);              
  digitalWrite(buzzerPin, HIGH);  
}

// show on lcd(monitor)
void showMsg(String l1, String l2) { 
  lcd.clear();
  lcd.setCursor(0,0); lcd.print(l1);
  lcd.setCursor(0,1); lcd.print(l2);
}

void generateNewQuiz() { // create math quiz
  int opType = random(0, 4); // pick +, -, *, /
  
  if (opType == 0) { // Addition
    num1 = random(10, 50); num2 = random(10, 50);
    correctAnswer = num1 + num2; mathOp = '+';
  } else if (opType == 1) { // Subtraction (positive result)
    num1 = random(20, 99); num2 = random(1, num1);
    correctAnswer = num1 - num2; mathOp = '-';
  } else if (opType == 2) { // Multiplication
    num1 = random(2, 10); num2 = random(2, 10);
    correctAnswer = num1 * num2; mathOp = '*';
  } else { // Division (no fraction)
    num2 = random(2, 10); correctAnswer = random(2, 10);
    num1 = num2 * correctAnswer; mathOp = '/';
  }
  
  userMsg = "";
  showMsg("Solve to Start:", String(num1) + " " + String(mathOp) + " " + String(num2) + " = ?");
}

void handleMath(char key) {// check if the answer from quiz is correct
  if (!key) return;
  if (key >= '0' && key <= '9') { // input number
    userMsg += key;
    showMsg(String(num1) + " " + String(mathOp) + " " + String(num2) + " = ?", "Ans: " + userMsg);
  } else if (key == '#') { // submit answer
    if (userMsg.toInt() == correctAnswer) { // if it's correct
      beep(100);  delay(100);  beep(200);
      currentState = MODE;
      showMsg("Correct! Lvl:1-3", "Press D for HS");
    } else { // if it's wrong
      beep(600); // Annoying sound
      showMsg("Wrong!", "Try Again...");
      delay(1000); generateNewQuiz();
    }
  } else if (key == '*') {// clear the answer
    userMsg = ""; 
    showMsg(String(num1) + " " + String(mathOp) + " " + String(num2) + " = ?", "Ans: ");
  }
}

void handleMode(char key) { //select the mode/see high score/clear high score
  if (key == 'D') {// see the high score
    showMsg("High Score:", String(highScore) + " pts");
    beep(100); delay(150); beep(100);
    delay(2000); showMsg("Lvl: 1-3, Press", "");
  } else if (key == '*') { // Clear the high score
    highScore = 0;
    EEPROM.write(0, 0); // clear at here
    showMsg("Data Cleared!", "High Score = 0");
    beep(50); delay(50); beep(50); delay(50); beep(50); 
    delay(1500); showMsg("Lvl: 1-3, Press", "");
  } else if (key >= '1' && key <= '3') {// select level of the game -> initialize the variables
    int difficulty = key - '0';
    baseSpeed = 1800 / (difficulty + 0.3); // Difficulty
    score = 0; 
    currentState = PLAY;
   // ready
    showMsg("Ready Player!", "Level " + String(difficulty));
    beep(200);  delay(500);
    beep(200);  delay(500);
    beep(600);  delay(200);
    
    gameStartTime = millis(); // start the time attack countdown
  }
}

void playGame() {// our game
  if (millis() - gameStartTime >= gameDurationLimit) { // stop the game if time runs out
    currentState = OVER;
    if (score > highScore) { // check if the score is higher than the highest score
      highScore = score; 
      EEPROM.write(0, highScore); // write down new high score
      showMsg("TIME'S UP!", "NEW HIGH: " + String(score));
      for (int b = 0; b < 5; b++) { beep(150);  delay(150); } 
    } else {
      showMsg("TIME'S UP!", "Score: " + String(score));
      beep(800); 
    }
    delay(2000);
    showMsg("Press any key", "to restart quiz"); 
    return;
  }

  // Anti-Cheat when the game hasnt create the question and player click.
  if(digitalRead(btnPins[0])==LOW || digitalRead(btnPins[1])==LOW || digitalRead(btnPins[2])==LOW) { 
    showMsg("RELEASE BUTTONS", "NO CHEATING!");
    beep(100); delay(100); beep(100); 
    delay(400); return;
  }

  int target = random(0, mynum); // create the random LED light 
  digitalWrite(ledPins[target], HIGH);
  showMsg("Whack it!", "Score: " + String(score));

  unsigned long start = millis(); // start counting time
  bool hit = false;
  int speed = baseSpeed - (score * 40); // if scrore is high -> More difficult
  if(speed < 350) speed = 350;

  // check if there is any click while player is still in time AND overall game time is not over
  while ((millis() - start < speed) && (millis() - gameStartTime < gameDurationLimit)) { 
    if (digitalRead(btnPins[target]) == LOW) {
      hit = true; score++;
      beep(80); //hit right one
      showMsg("HIT!", "Score: " + String(score));
      break;
    }
   
    // hit wrong one
    for(int i=0; i<mynum; i++) {
      if(i != target && digitalRead(btnPins[i]) == LOW) {
        if(score > 0) score--;
        beep(300); // Annoying sound
        showMsg("WRONG!", "Score: " + String(score));
        delay(200);
      }
    }
  }
  
  digitalWrite(ledPins[target], LOW);
  
  if (millis() - gameStartTime >= gameDurationLimit) {
      return; // prevent MISS msg if time is exactly up
  }

  if(!hit) {
    beep(250);
    showMsg("MISS!", "Score: " + String(score)); delay(400);
  } else {
    delay(100);
  }
}

