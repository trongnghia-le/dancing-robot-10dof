#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver board1 = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN 102
#define SERVOMAX 512

void setup() {
  Serial.begin(9600);
  Serial.println("16 channel Servo test!");
  board1.begin();
  board1.setPWMFreq(50);
}

void loop() {
  for (int i = 0; i < 10; i++) {
    setServoAngle(i, 90);
  }

  // Động tác Servo 0,1,2,3 đồng thời và Servo 6,7,8,9 đồng thời lặp lại 3 lần
  for (int i = 0; i < 3; i++) {
    smoothMoveSimultaneously(90, 120, 5);
    smoothMoveSimultaneously(120, 90, 5);
    smoothMoveSimultaneously(90, 60, 5);
    smoothMoveSimultaneously(60, 90, 5);
    smoothMoveFourServosNew(6, 7, 8, 9, 90, 180, 90, 0, 90, 0, 90, 180, 5);
    smoothMoveFourServosNew(6, 7, 8, 9, 180, 90, 180, 90, 0, 90, 0, 90, 5);
    smoothMoveFourServosNew(6, 7, 8, 9, 90, 0, 90, 180, 90, 180, 90, 0, 1);
    smoothMoveFourServosNew(6, 7, 8, 9, 90, 0, 90, 180, 90, 180, 90, 0, 1);
  }
  // Động tác Servo 4 và 5 đồng thời
  smoothMoveServo4and5(90, 180, 90, 0, 10);
  //động tác thứ 2 của servo 6,7,8,9
  smoothMoveFourServosNew(6, 7, 8, 9, 90, 0, 90, 180, 90, 180, 90, 0, 1);
  delay(1000);
  smoothMoveFourServosNew(6, 7, 8, 9, 90, 0, 90, 180, 90, 180, 90, 0, 1);
  delay(1000);
  smoothMoveServo4and5(180, 90, 0, 90, 10);
  delay(1000);
  //động tác thứ 2 của servo 6,7,8,9
  smoothMoveFourServosNew(6, 7, 8, 9, 90, 0, 90, 180, 90, 180, 90, 0, 1);
  delay(1000);
  smoothMoveFourServosNew(6, 7, 8, 9, 90, 0, 90, 180, 90, 180, 90, 0, 1);
  delay(1000);
  // kết hợp servo 4 + 6,7,8,9
  smoothMoveServo4andFourServos(90, 180, 90, 0, 90, 180, 90, 0, 90, 180, 5);
  delay(1000);
  smoothMoveServo4andFourServos(180, 90, 0, 90, 180, 90, 180, 90, 0, 90, 5);
  delay(1000);
//kết hợp servo 5 + 6,7,8,9
  smoothMoveServo5AndFourServos(90,0, 90, 180, 90,0, 90, 0,90, 180,5);
  delay(1000);
  smoothMoveServo5AndFourServos(0 ,90, 180, 90,0, 90,0, 90,180, 90,5);
  delay(1000);          
  
}

int angleToPulse(int ang) {
  // Chuyển đổi góc (độ) thành xung PWM tương ứng
  int pulse = map(ang, 0, 180, SERVOMIN, SERVOMAX);

  // In ra màn hình giá trị góc và xung PWM (chỉ để debug)
  Serial.print("Angle: ");
  Serial.print(ang);
  Serial.print(" pulse: ");
  Serial.println(pulse);

  return pulse;
}

void smoothMoveSimultaneously(int startAngle, int endAngle, int stepDelay) {
  // Hàm di chuyển đồng thời các servo từ góc startAngle đến góc endAngle
  if (startAngle < endAngle) {
    for (int angle = startAngle; angle <= endAngle; angle++) {
      int pulse = angleToPulse(angle);
      board1.setPWM(0, 0, pulse);
      board1.setPWM(1, 0, pulse);
      board1.setPWM(2, 0, pulse);
      board1.setPWM(3, 0, pulse);
      delay(stepDelay);
    }
  } else {
    for (int angle = startAngle; angle >= endAngle; angle--) {
      int pulse = angleToPulse(angle);
      board1.setPWM(0, 0, pulse);
      board1.setPWM(1, 0, pulse);
      board1.setPWM(2, 0, pulse);
      board1.setPWM(3, 0, pulse);
      delay(stepDelay);
    }
  }
}

void smoothMoveServo(int servo, int startAngle, int endAngle, int stepDelay) {
  // Hàm di chuyển một servo từ góc startAngle đến góc endAngle
  if (startAngle < endAngle) {
    for (int angle = startAngle; angle <= endAngle; angle++) {
      int pulse = angleToPulse(angle);
      board1.setPWM(servo, 0, pulse);
      delay(stepDelay);
    }
  } else {
    for (int angle = startAngle; angle >= endAngle; angle--) {
      int pulse = angleToPulse(angle);
      board1.setPWM(servo, 0, pulse);
      delay(stepDelay);
    }
  }
}
void smoothMoveFourServosNew(int servo1, int servo2, int servo3, int servo4, int startAngle1, int endAngle1, int startAngle2, int endAngle2, int startAngle3, int endAngle3, int startAngle4, int endAngle4, int stepDelay) {
  // Tạo hàm di chuyển đồng thời 4 servo theo hướng khác nhau
  int step = 5; // Tăng bước góc để quay nhanh hơn

  // Xác định số bước dựa vào servo có quãng đường di chuyển lớn nhất
  int stepCount = max4(abs(endAngle1 - startAngle1), abs(endAngle2 - startAngle2), abs(endAngle3 - startAngle3), abs(endAngle4 - startAngle4)) / step;

  float step1 = (float)(endAngle1 - startAngle1) / stepCount;
  float step2 = (float)(endAngle2 - startAngle2) / stepCount;
  float step3 = (float)(endAngle3 - startAngle3) / stepCount;
  float step4 = (float)(endAngle4 - startAngle4) / stepCount;

  for (int i = 0; i <= stepCount; i++) {
    int angle1 = startAngle1 + step1 * i;
    int angle2 = startAngle2 + step2 * i;
    int angle3 = startAngle3 + step3 * i;
    int angle4 = startAngle4 + step4 * i;

    board1.setPWM(servo1, 0, angleToPulse(angle1));
    board1.setPWM(servo2, 0, angleToPulse(angle2));
    board1.setPWM(servo3, 0, angleToPulse(angle3));
    board1.setPWM(servo4, 0, angleToPulse(angle4));

    delay(stepDelay);
  }
}

void smoothMoveFourServos(int servo1, int servo2, int servo3, int servo4, int startAngle1, int endAngle1, int startAngle2, int endAngle2, int stepDelay) {
  // Hàm di chuyển đồng thời 4 servo với hai hướng khác nhau
  int step = 5; // Tăng bước góc để quay nhanh hơn
  int stepCount = abs(endAngle1 - startAngle1) > abs(endAngle2 - startAngle2) ? abs(endAngle1 - startAngle1) / step : abs(endAngle2 - startAngle2) / step;
  float step1 = (float)(endAngle1 - startAngle1) / stepCount;
  float step2 = (float)(endAngle2 - startAngle2) / stepCount;

  for (int i = 0; i <= stepCount; i++) {
    int angle1 = startAngle1 + step1 * i;
    int angle2 = startAngle2 + step2 * i;

    board1.setPWM(servo1, 0, angleToPulse(angle1));
    board1.setPWM(servo2, 0, angleToPulse(angle1));
    board1.setPWM(servo3, 0, angleToPulse(angle2));
    board1.setPWM(servo4, 0, angleToPulse(angle2));

    delay(stepDelay);
  }
}
void smoothMoveServo5AndFourServos(int startAngle5, int endAngle5, int startAngle6, int endAngle6, int startAngle7, int endAngle7, int startAngle8, int endAngle8, int startAngle9, int endAngle9, int stepDelay) 
{
    int step = 5; // Bước di chuyển của góc

    // Xác định số bước dựa vào servo có quãng đường di chuyển lớn nhất
    int stepCount = max4(abs(endAngle5 - startAngle5),abs(endAngle6 - startAngle6),abs(endAngle7 - startAngle7),abs(endAngle8 - startAngle8)) / step;

    float step5 = (float)(endAngle5 - startAngle5) / stepCount;
    float step6 = (float)(endAngle6 - startAngle6) / stepCount;
    float step7 = (float)(endAngle7 - startAngle7) / stepCount;
    float step8 = (float)(endAngle8 - startAngle8) / stepCount;
    float step9 = (float)(endAngle9 - startAngle9) / stepCount;

    for (int i = 0; i <= stepCount; i++) {
        int angle5 = startAngle5 + step5 * i;
        int angle6 = startAngle6 + step6 * i;
        int angle7 = startAngle7 + step7 * i;
        int angle8 = startAngle8 + step8 * i;
        int angle9 = startAngle9 + step9 * i;

        board1.setPWM(5, 0, angleToPulse(angle5));
        board1.setPWM(6, 0, angleToPulse(angle6));
        board1.setPWM(7, 0, angleToPulse(angle7));
        board1.setPWM(8, 0, angleToPulse(angle8));
        board1.setPWM(9, 0, angleToPulse(angle9));

        delay(stepDelay);
    }
}

void smoothMoveServo4and5(int startAngle4, int endAngle4, int startAngle5, int endAngle5, int stepDelay) {
  // Tạo hàm di chuyển đồng thời servo 4 và servo 5
  int step = 3; // Bước góc
  int stepCount = max(abs(endAngle4 - startAngle4), abs(endAngle5 - startAngle5)) / step;

  float step4 = (float)(endAngle4 - startAngle4) / stepCount;
  float step5 = (float)(endAngle5 - startAngle5) / stepCount;

  for (int i = 0; i <= stepCount; i++) {
    int angle4 = startAngle4 + step4 * i;
    int angle5 = startAngle5 + step5 * i;

    // Di chuyển servo 4 và servo 5 đồng thời
    board1.setPWM(4, 0, angleToPulse(angle4));
    board1.setPWM(5, 0, angleToPulse(angle5));

    delay(stepDelay);
  }
}
void smoothMoveServo4andFourServos(int startAngle4, int endAngle4, int startAngle6, int endAngle6, int startAngle7, int endAngle7, int startAngle8, int endAngle8, int startAngle9, int endAngle9, int stepDelay) {
  // Tạo hàm di chuyển đồng thời servo 4 và servo 6, 7, 8, 9
  int step = 5; // Bước góc
  int stepCount = max(abs(endAngle4 - startAngle4), max(abs(endAngle6 - startAngle6), max(abs(endAngle7 - startAngle7), max(abs(endAngle8 - startAngle8), abs(endAngle9 - startAngle9))))) / step;

  float step4 = (float)(endAngle4 - startAngle4) / stepCount;
  float step6 = (float)(endAngle6 - startAngle6) / stepCount;
  float step7 = (float)(endAngle7 - startAngle7) / stepCount;
  float step8 = (float)(endAngle8 - startAngle8) / stepCount;
  float step9 = (float)(endAngle9 - startAngle9) / stepCount;

  for (int i = 0; i <= stepCount; i++) {
    int angle4 = startAngle4 + step4 * i;
    int angle6 = startAngle6 + step6 * i;
    int angle7 = startAngle7 + step7 * i;
    int angle8 = startAngle8 + step8 * i;
    int angle9 = startAngle9 + step9 * i;

    // Di chuyển servo 4 và servo 6, 7, 8, 9 đồng thời
    board1.setPWM(4, 0, angleToPulse(angle4));
    board1.setPWM(6, 0, angleToPulse(angle6));
    board1.setPWM(7, 0, angleToPulse(angle7));
    board1.setPWM(8, 0, angleToPulse(angle8));
    board1.setPWM(9, 0, angleToPulse(angle9));

    delay(stepDelay);
  }
}
void setServoAngle(int servo, int angle) {
  // Hàm đặt một servo ở góc cố định
  int pulse = angleToPulse(angle);
  board1.setPWM(servo, 0, pulse);
}
int max2(int a, int b) {
  return (a > b) ? a : b;
}

int max4(int a, int b, int c, int d) {
  return max2(max2(a, b), max2(c, d));
}

