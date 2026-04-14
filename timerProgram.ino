const int powerButtonPin = 13;
const int snoozeButtonPin = 12;
const int ledPin = 11;
const int buzzer = 8;

int pwrButtonState = 0;
bool isAlarming = false;

unsigned long timer = 0; //10,000 ms or 10 s
unsigned long snooze = 10000; //5,000 ms or 5 s


void setup() {

  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
  pinMode(powerButtonPin, INPUT_PULLUP); // Initial State is 1 (HIGH)
  pinMode(snoozeButtonPin, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  unsigned long currentTime = millis(); //Time since Arduino has been on
  int pwrButtonState = digitalRead(powerButtonPin); // Reads whether button was pressed or not
  int snoozeState = digitalRead(snoozeButtonPin);
  //Turns alarm on or off (POWER BUTTON)
  if(pwrButtonState == LOW){
    if(!isAlarming){ //Only continues if alarm isn't on
      Serial.println("ALARM ON");
      isAlarming = true; //turns on alarm
      timer = currentTime + 10000 ; //creates a 10 second timer
      digitalWrite(ledPin, HIGH); //turns on light
    } 
    else{ //If alarm is already on, this turns it off
    isAlarming = false; //turns off alarm
      noTone(buzzer); //turns off buzzer
      digitalWrite(ledPin, LOW); //turns off light
      Serial.println("ALARM OFF");
    }
    delay(300);//prevent accidental double clicks
  }


  //turns on buzzer if timer goes off
  if(currentTime >= timer && isAlarming == true){
    tone(buzzer,1000); // 1kHz beep
    if(snoozeState == LOW){
      Serial.println("SNOOZING...");
      timer += snooze; //adds 5 seconds to timer
      noTone(buzzer);//turns alarm off
    }
  }

  delay(50);
}
