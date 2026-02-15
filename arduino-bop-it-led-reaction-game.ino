// ==== Pins ====
const int LED_PIN_RED = 2;
const int LED_PIN_GREEN = 4;
const int BTN_PIN_RED = 7;
const int BTN_PIN_GREEN = 8;
const int BUZZER_PIN = 11;

// ==== Game settings ====
unsigned long timeLimitMs = 1500;
const unsigned long minTimeLimitMs = 300;

// Random wait before "GO!"
unsigned long waitMinMs = 1000;
unsigned long waitMaxMs = 4000;

// ==== Game state ====
enum State { IDLE, WAIT_RANDOM, GO, GAME_OVER };
State state = IDLE;

unsigned long stateStartMs = 0;
unsigned long goStartMs = 0;
unsigned long randomWaitMs = 0;
unsigned long choice = 0;
unsigned long selected_led = 0;
unsigned long selected_btn = 0;
unsigned long wrong_button = 0;
int score = 0;

// Button edge detection
bool lastBtn = HIGH;

void setup() {
  pinMode(LED_PIN_RED, OUTPUT);
  pinMode(BTN_PIN_RED, INPUT_PULLUP);
  pinMode(BTN_PIN_GREEN, INPUT_PULLUP);
  pinMode(LED_PIN_GREEN,OUTPUT);

  digitalWrite(LED_PIN_RED, LOW);
  digitalWrite(LED_PIN_GREEN, LOW);
  noTone(BUZZER_PIN);

  Serial.begin(9600);
  randomSeed(analogRead(A0));

  startNewRound();
}

void loop() {
  // Read button with simple edge detection
  bool btn = digitalRead(selected_btn);
  bool wrong_btn = digitalRead(wrong_button);
  bool pressed = (lastBtn == HIGH && btn == LOW);
  lastBtn = btn;

  unsigned long now = millis();

  switch (state) {
    case IDLE:
      break;

    case WAIT_RANDOM: {
      // False start
      //pressed during waiting = lose
      if (pressed) {
        lose("False start!");
        break;
      }

      // Time to say GO
      if (now - stateStartMs >= randomWaitMs) {
        state = GO;
        goStartMs = now;
        digitalWrite(selected_led, HIGH);
        tone(BUZZER_PIN, 1200); // GO tone
        Serial.println("GO!");
      }
      break;
    }

    case GO: {
      // Stop the tone shortly after GO
      if (now - goStartMs >= 120) {
        noTone(BUZZER_PIN);
      }
      if(wrong_btn == LOW){
        lose("Wrong button!");
      }

      // Player pressed in time = success
      if (pressed) {
        win(now - goStartMs);
        break;
      }

      // Timeout = lose
      if (now - goStartMs > timeLimitMs) {
        lose("Too slow!");
      }
      break;
    }

    case GAME_OVER: {
      // Hold button to restart
      if (btn == LOW) { // held down
        
        static unsigned long holdStart = 0;
        if (holdStart == 0) holdStart = now;
        if (now - holdStart > 600) {
          holdStart = 0;
          resetGame();
          startNewRound();
        }
      } else {
        // not holding
        // reset hold timer
        static unsigned long holdStart = 0;
        holdStart = 0;
      }
      break;
    }
  }
}

void startNewRound() {
  digitalWrite(LED_PIN_RED, LOW);
  digitalWrite(LED_PIN_GREEN, LOW);

  noTone(BUZZER_PIN);

  choice = random(0,2);
  selected_led = choice == 0 ? LED_PIN_RED:LED_PIN_GREEN;
  wrong_button = choice == 0 ? BTN_PIN_GREEN:BTN_PIN_RED;
  selected_btn = choice == 0? BTN_PIN_RED:BTN_PIN_GREEN;

  randomWaitMs = random(waitMinMs, waitMaxMs + 1);
  stateStartMs = millis();
  state = WAIT_RANDOM;

  Serial.print("Round ");
  Serial.print(score + 1);
  Serial.print(" | timeLimitMs=");
  Serial.print(timeLimitMs);
  Serial.println(" | Wait...");
}

void win(unsigned long reactionMs) {
  digitalWrite(selected_led, LOW);

  // Success chirp
  tone(BUZZER_PIN, 1800);
  delay(70);
  tone(BUZZER_PIN, 2200);
  delay(70);
  noTone(BUZZER_PIN);

  score++;
  if(score%5 == 0){
      celebrate();
  }

  Serial.print("✅ Nice! Reaction: ");
  Serial.print(reactionMs);
  Serial.print(" ms | Score: ");
  Serial.println(score);

  // Increase difficulty
  if (timeLimitMs > minTimeLimitMs) {
    timeLimitMs = (unsigned long)(timeLimitMs * 0.70);
    if (timeLimitMs < minTimeLimitMs) timeLimitMs = minTimeLimitMs;
  }

  delay(250); 
  startNewRound();
}

void lose(const char* reason) {
  digitalWrite(LED_PIN_RED, LOW);
  digitalWrite(LED_PIN_GREEN, LOW);
  
  noTone(BUZZER_PIN);

  // Failure sound
  tone(BUZZER_PIN, 300);
  delay(250);
  noTone(BUZZER_PIN);

  Serial.print("❌");
  Serial.print(reason);
  Serial.print(" Final score: ");
  Serial.println(score);

  Serial.println("Hold the button ~1 second to restart.");

  state = GAME_OVER;
}

void resetGame() {
  score = 0;
  timeLimitMs = 1500;
  Serial.println("Restarted!");
}

void celebrate() {
  tone(BUZZER_PIN, 1200);
  delay(80);
  
  tone(BUZZER_PIN, 1500);
  delay(80);
  
  tone(BUZZER_PIN, 2000);
  delay(150);

  noTone(BUZZER_PIN);
}

