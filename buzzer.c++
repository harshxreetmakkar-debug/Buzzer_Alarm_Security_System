String password = "1234";
String input = "";

int led = 7;
int buzzer = 6;

int attempts = 0;
bool locked = false;

void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  Serial.println("Enter 4-digit Password:");
}

void loop() {

  // if system locked → do nothing
  if (locked) {
    return;
  }

  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n' || c == '\r' || c == ' ') {
      continue;
    }

    input += c;
    Serial.print(c);

    if (input.length() == 4) {
      Serial.println();

      if (input == password) {
        digitalWrite(led, HIGH);
        digitalWrite(buzzer, LOW);
        Serial.println("Access Granted");

        attempts = 0; // reset attempts
      } else {
        digitalWrite(led, LOW);
        attempts++;

        Serial.print("Wrong Attempt: ");
        Serial.println(attempts);

        // short buzzer beep
        for (int i = 0; i < 2; i++) {
          digitalWrite(buzzer, HIGH);
          delay(1000);
          digitalWrite(buzzer, LOW);
          delay(1000);
        }

        // 🔒 LOCK SYSTEM AFTER 3 WRONG ATTEMPTS
        if (attempts >= 3) {
          locked = true;
          Serial.println("SYSTEM LOCKED!");

          // long alarm
          digitalWrite(buzzer, HIGH);
          delay(7000);
          digitalWrite(buzzer, LOW);
        }
      }

      input = "";
      Serial.println("Enter Password Again:");
    }
  }
}