// Combined Pressure + Joystick Controller

// —— Pressure sensor pins ——  
const int PRESS_OUT = 2;  // HX710 data  
const int PRESS_SCK = 3;  // HX710 clock  

// —— Joystick pins ——  
const int JOY_SW  = 9;   // switch  
const int JOY_X   = A0;  // X axis  
const int JOY_Y   = A1;  // Y axis  

int prev_state = 0;

void setup() {
  // Serial for both sensor & joystick
  Serial.begin(9600);

  // HX710 setup
  pinMode(PRESS_OUT, INPUT);
  pinMode(PRESS_SCK, OUTPUT);

  // Joystick switch pull-up
  pinMode(JOY_SW, INPUT);
  digitalWrite(JOY_SW, HIGH);
}

void loop() {
  // —— 1) Pressure read & click output ——  
  // wait for conversion ready
  while (digitalRead(PRESS_OUT)) {}

  long result = 0;
  // read 24 bits
  for (int i = 0; i < 24; i++) {
    digitalWrite(PRESS_SCK, HIGH);
    digitalWrite(PRESS_SCK, LOW);
    result <<= 1;
    if (digitalRead(PRESS_OUT)) result++;
  }
  // convert two’s-complement
  result ^= 0x800000;
  // advance HX710 for next reading
  for (int i = 0; i < 3; i++) {
    digitalWrite(PRESS_SCK, HIGH);
    digitalWrite(PRESS_SCK, LOW);
  }

  // classify & print
  if (result >= 9129222 && result <= 9750631) {
    Serial.println("Single click");
  }
  else if (result >= 10000000) {
    Serial.println("Double click");
  }
  // else 8 000 000–8 999 999: normal → nothing

  // —— 2) Joystick read & print ——  
  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);
  int z = 0;

  // map X
  int xpos = 0;
  if (x >= 550) xpos = map(x, 550, 1023, 0, 10);
  else if (x <= 450) xpos = map(x, 450, 0, 0, -10);

  // map Y
  int ypos = 0;
  if (y >= 550) ypos = map(y, 550, 1023, 0, 10);
  else if (y <= 450) ypos = map(y, 450, 0, 0, -10);

  // switch
  int curr_state = digitalRead(JOY_SW);
  if (curr_state == HIGH && prev_state == LOW) {
    z = 1;
  }
  prev_state = curr_state;

  // only print if movement or press
  if (xpos != 0 || ypos != 0 || z == 1) {
    Serial.print(xpos);
    Serial.print(':');
    Serial.print(ypos);
    Serial.print(':');
    Serial.println(z);
  }

  delay(10);  // adjust as needed
}
