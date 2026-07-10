// // Motor Pins
// #define LF_PIN1 16
// #define LF_PIN2 17
// #define LB_PIN1 18
// #define LB_PIN2 19

// #define RF_PIN1 21
// #define RF_PIN2 22
// #define RB_PIN1 23
// #define RB_PIN2 25

// void setup() {
//   Serial.begin(115200);

//   // Set all pins as outputs
//   pinMode(LF_PIN1, OUTPUT);
//   pinMode(LF_PIN2, OUTPUT);
//   pinMode(LB_PIN1, OUTPUT);
//   pinMode(LB_PIN2, OUTPUT);
//   pinMode(RF_PIN1, OUTPUT);
//   pinMode(RF_PIN2, OUTPUT);
//   pinMode(RB_PIN1, OUTPUT);
//   pinMode(RB_PIN2, OUTPUT);

//   Serial.println("Motor Tester Ready!");
// }

// void loop() {
//   // Test Left Front Motor
//   Serial.println("Testing LEFT FRONT Motor FORWARD");
//   digitalWrite(LF_PIN1, LOW);
//   digitalWrite(LF_PIN2, HIGH);
//   delay(2000);
//   stopAll();

//   Serial.println("Testing LEFT FRONT Motor BACKWARD");
//   digitalWrite(LF_PIN1, HIGH);
//   digitalWrite(LF_PIN2, LOW);
//   delay(2000);
//   stopAll();

//   // Test Left Back Motor
//   Serial.println("Testing LEFT BACK Motor FORWARD");
//   digitalWrite(LB_PIN1, HIGH);
//   digitalWrite(LB_PIN2, LOW);
//   delay(2000);
//   stopAll();

//   Serial.println("Testing LEFT BACK Motor BACKWARD");
//   digitalWrite(LB_PIN1, LOW);
//   digitalWrite(LB_PIN2, HIGH);
//   delay(2000);
//   stopAll();

//   // Test Right Front Motor
//   Serial.println("Testing RIGHT FRONT Motor FORWARD");
//   digitalWrite(RF_PIN1, HIGH);
//   digitalWrite(RF_PIN2, LOW);
//   delay(2000);
//   stopAll();

//   Serial.println("Testing RIGHT FRONT Motor BACKWARD");
//   digitalWrite(RF_PIN1, LOW);
//   digitalWrite(RF_PIN2, HIGH);
//   delay(2000);
//   stopAll();

//   // Test Right Back Motor
//   Serial.println("Testing RIGHT BACK Motor FORWARD");
//   digitalWrite(RB_PIN1, LOW);
//   digitalWrite(RB_PIN2, HIGH);
//   delay(2000);
//   stopAll();

//   Serial.println("Testing RIGHT BACK Motor BACKWARD");
//   digitalWrite(RB_PIN1, HIGH);
//   digitalWrite(RB_PIN2, LOW);
//   delay(2000);
//   stopAll();

//   Serial.println("All motors tested. Looping again...");
//   delay(3000); // Pause before repeating
// }

// void stopAll() {
//   digitalWrite(LF_PIN1, LOW);
//   digitalWrite(LF_PIN2, LOW);
//   digitalWrite(LB_PIN1, LOW);
//   digitalWrite(LB_PIN2, LOW);
//   digitalWrite(RF_PIN1, LOW);
//   digitalWrite(RF_PIN2, LOW);
//   digitalWrite(RB_PIN1, LOW);
//   digitalWrite(RB_PIN2, LOW);
//   delay(1000); // short pause between tests
// }
// ------------------- Pin Definitions -------------------
// ------------------- Pin Definitions -------------------
#define LF_PIN1 16
#define LF_PIN2 17
#define LB_PIN1 18
#define LB_PIN2 19

#define RF_PIN1 21
#define RF_PIN2 22
#define RB_PIN1 23
#define RB_PIN2 25

#define LDR_PIN1 34   // Left LDR
#define LDR_PIN2 35   // Right LDR

// ------------------- Parameters -------------------
#define LDR_THRESHOLD 3000   // Only move if above this

// ------------------- Setup -------------------
void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(LF_PIN1, OUTPUT);
  pinMode(LF_PIN2, OUTPUT);
  pinMode(LB_PIN1, OUTPUT);
  pinMode(LB_PIN2, OUTPUT);
  pinMode(RF_PIN1, OUTPUT);
  pinMode(RF_PIN2, OUTPUT);
  pinMode(RB_PIN1, OUTPUT);
  pinMode(RB_PIN2, OUTPUT);

  // Sensor pins
  pinMode(LDR_PIN1, INPUT);
  pinMode(LDR_PIN2, INPUT);

  stop();
  Serial.println("Light Follower (Threshold 3000, Max Power) Ready!");
}

// ------------------- Main Loop -------------------
void loop() {
  int rawLeft = analogRead(LDR_PIN1);
  int rawRight = analogRead(LDR_PIN2);

  Serial.print("Left: "); Serial.print(rawLeft);
  Serial.print(" | Right: "); Serial.println(rawRight);

  stop(); // default stop

  if (rawLeft > LDR_THRESHOLD && rawRight > LDR_THRESHOLD) {
    // Both sides see strong light → forward
    left_forward();
    right_forward();
    Serial.println("Action: FORWARD");
  }
  else if (rawLeft > LDR_THRESHOLD) {
    // Only left sees strong light → move left side
    left_forward();
    Serial.println("Action: LEFT SIDE ONLY");
  }
  else if (rawRight > LDR_THRESHOLD) {
    // Only right sees strong light → move right side
    right_forward();
    Serial.println("Action: RIGHT SIDE ONLY");
  }
  else {
    // Neither side strong → stop
    stop();
    Serial.println("Action: STOP");
  }

  delay(200);
}

// ------------------- Motor Control -------------------
void left_forward(){
  digitalWrite(LF_PIN1, LOW);
  digitalWrite(LF_PIN2, HIGH);  // full power
  digitalWrite(LB_PIN1, HIGH);  // full power
  digitalWrite(LB_PIN2, LOW);
}

void right_forward(){
  digitalWrite(RF_PIN1, LOW);
  digitalWrite(RF_PIN2, HIGH);  // full power
  digitalWrite(RB_PIN1, LOW);
  digitalWrite(RB_PIN2, HIGH);  // full power
}

void stop(){
  digitalWrite(LF_PIN1, LOW);
  digitalWrite(LF_PIN2, LOW);
  digitalWrite(LB_PIN1, LOW);
  digitalWrite(LB_PIN2, LOW);

  digitalWrite(RF_PIN1, LOW);
  digitalWrite(RF_PIN2, LOW);
  digitalWrite(RB_PIN1, LOW);
  digitalWrite(RB_PIN2, LOW);
}