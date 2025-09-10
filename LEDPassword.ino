#include <Keypad.h>

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

// LED setup (use LED_BUILTIN or your wired LED pin, e.g., 13 on Uno)
const int LED_PIN = 53;

// Password configuration
const char PASSWORD[] = "123A";                 // change to your desired code
const uint8_t PASS_LEN = sizeof(PASSWORD) - 1;  // length without null terminator

char input[8];            // buffer for entered keys (make sure it's >= PASS_LEN + 1)
uint8_t idx = 0;          // current input position

// Optional: keep LED on for a duration after success
const unsigned long LED_ON_MS = 5000;
bool ledOn = false;
unsigned long ledOnSince = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  clearInput();
}

void loop() {
  // Turn off LED after timeout (if using timed success)
  if (ledOn && (millis() - ledOnSince >= LED_ON_MS)) {
    digitalWrite(LED_PIN, LOW);
    ledOn = false;
  }

  char key = keypad.getKey();
  if (!key) return; // no key pressed

  Serial.print("Key: ");
  Serial.println(key);

  if (key == '*') {
    // backspace / clear
    clearInput();
    Serial.println("Cleared");
  } else if (key == '#') {
    // submit
    input[idx] = '\0';
    if (idx == PASS_LEN && strncmp(input, PASSWORD, PASS_LEN) == 0) {
      Serial.println("Password OK");
      digitalWrite(LED_PIN, HIGH);
      ledOn = true;
      ledOnSince = millis();
    } else {
      Serial.println("Wrong password");
      // optional: blink LED to indicate error
      blinkError();
    }
    clearInput();
  } else {
    // regular key: append if room
    if (idx < sizeof(input) - 1) {
      input[idx++] = key;
      Serial.print("Entered: ");
      Serial.println(inputPartial());
      // Optional: auto-submit when length reached
      if (idx == PASS_LEN) {
        // Auto-submit on exact-length entry (remove this block if you prefer pressing '#')
        input[idx] = '\0';
        if (strncmp(input, PASSWORD, PASS_LEN) == 0) {
          Serial.println("Password OK");
          digitalWrite(LED_PIN, HIGH);
          ledOn = true;
          ledOnSince = millis();
        } else {
          Serial.println("Wrong password");
          blinkError();
        }
        clearInput();
      }
    } else {
      // buffer full: indicate error and reset
      Serial.println("Input too long, cleared");
      blinkError();
      clearInput();
    }
  }
}

void clearInput() {
  memset(input, 0, sizeof(input));
  idx = 0;
}

const char* inputPartial() {
  static char temp[8];
  memcpy(temp, input, idx);
  temp[idx] = '\0';
  return temp;
}

void blinkError() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(150);
    digitalWrite(LED_PIN, LOW);
    delay(150);
  }

}