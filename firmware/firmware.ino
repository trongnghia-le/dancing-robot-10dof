#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver board1 = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN  102
#define SERVOMAX  512
#define SERVO_FREQ 50
#define SOUND_SENSOR_PIN A0

int centerPos[10] = {90, 90, 90, 90, 90, 90, 90, 90, 90, 90}; 
int soundThreshold = 600; 
int noiseFloor = 0;
unsigned long beatTimer = 0;

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A1));
  board1.begin();
  board1.setPWMFreq(SERVO_FREQ);
  Serial.println("Robot khoi dong ...");
  long sum = 0;
  for(int i=0; i<50; i++) { sum += analogRead(SOUND_SENSOR_PIN); delay(5); }
  noiseFloor = sum / 50;
  soundThreshold = noiseFloor + 80; 
  moveToHome();
  delay(1000);
}

void loop() {
  int soundLevel = analogRead(SOUND_SENSOR_PIN);
  if (soundLevel > soundThreshold && (millis() - beatTimer > 200)) {
    Serial.println("BEAT DROP! Quẩy lên!");
    int style = random(1, 5); 
    long duration = 3000; 
    long startTime = millis();

    while(millis() - startTime < duration) {
       switch(style) {
         case 1: dance_Moonwalk(); break;
         case 2: dance_Twerk(); break;    
         case 3: dance_Zombie(); break; 
         case 4: dance_CrazyWave(); break;
       }
    }
    beatTimer = millis();
    moveToHome(); 
  }
}

// đi bộ
void dance_Moonwalk() {
  double speed = 0.008; 
  double t = millis() * speed;
  setServo(4, 90 + 30 * sin(t)); 
  setServo(5, 90 + 30 * sin(t + PI));
  setServo(6, 90 + 15 * sin(t + PI/2));
  setServo(7, 90 + 15 * sin(t + PI + PI/2));
  setServo(8, 90 - 15 * sin(t)); 
  setServo(9, 90 - 15 * sin(t + PI));
  setServo(0, 90 + 40 * sin(t + PI));
  setServo(2, 90 + 40 * sin(t));     
}

//lắc hông & mông
void dance_Twerk() {
  double speed = 0.015; 
  double t = millis() * speed;
  setServo(4, 90 + 20 * sin(t));
  setServo(5, 90 + 20 * sin(t)); 
  setServo(6, 120 + 10 * sin(t*2)); 
  setServo(7, 60 - 10 * sin(t*2));  
  setServo(0, 150 + 20 * sin(t));
  setServo(1, 90 + 30 * cos(t));
  setServo(2, 30 - 20 * sin(t));
  setServo(3, 90 + 30 * cos(t));
}

// zombie
void dance_Zombie() {
  double speed = 0.004; 
  double t = millis() * speed;
  
  setServo(8, 90 + 25 * sin(t)); 
  setServo(9, 90 + 25 * sin(t)); 
  setServo(6, 90 + 10 * sin(t)); 
  setServo(7, 90 - 10 * sin(t));
  setServo(0, 60 + 15 * sin(t*1.5));
  setServo(2, 120 + 15 * sin(t*1.5 + PI));
  setServo(1, 45 + 10 * sin(t*2)); 
  setServo(3, 135 + 10 * sin(t*2));
}

// Múa quạt
void dance_CrazyWave() {
  double speed = 0.02; 
  double t = millis() * speed;

  setServo(0, 90 + 60 * sin(t));
  setServo(1, 90 + 60 * sin(t + PI/3));
  setServo(2, 90 + 60 * sin(t + PI));
  setServo(3, 90 + 60 * sin(t + PI + PI/3));
  
  // Chân dậm tại chỗ theo nhịp Bass
  setServo(6, 90 + 20 * sin(t*0.5)); 
  setServo(7, 90 - 20 * sin(t*0.5)); 
}

void setServo(int id, int angle) {
  if(angle < 0) angle = 0;
  if(angle > 180) angle = 180;
  int pulse = map(angle, 0, 180, SERVOMIN, SERVOMAX);
  board1.setPWM(id, 0, pulse);
}

void moveToHome() {
  for(int i=0; i<10; i++) setServo(i, centerPos[i]);
}