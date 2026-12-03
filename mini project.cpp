#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ตั้งค่าจอ LCD I2C (หากจอไม่ขึ้นข้อความ ให้ลองเปลี่ยน 0x27 เป็น 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// กำหนดขาอุปกรณ์บน Arduino UNO
#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 8  // ขาต่อลำโพงแจ้งเตือน (ถ้าไม่ต่อ ก็ใช้งานโค้ดนี้ได้ปกติ)

// ตั้งค่าขนาดถังขยะ (เซนติเมตร)
const float BIN_DEPTH_CM = 40.0;   // ความลึกจากฝาถึงก้นถัง (ปรับตามถังจริง)
const float ALERT_PERCENT = 80.0;  // แจ้งเตือนเมื่อขยะเกิน 80%

void setup() {
  Serial.begin(9600);
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Trash Bin");
  delay(1500);
  lcd.clear();
}

void loop() {
  // สั่งยิงคลื่นอัลตราโซนิก
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // อ่านระยะเวลาสะท้อนกลับ
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  
  if (duration == 0) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    delay(500);
    return;
  }

  // คำนวณระยะทางและเปอร์เซ็นต์ขยะ
  float distanceCm = (duration * 0.0343) / 2.0;
  float trashHeight = BIN_DEPTH_CM - distanceCm;
  if (trashHeight < 0) trashHeight = 0;

  float fillPercent = (trashHeight / BIN_DEPTH_CM) * 100.0;
  if (fillPercent > 100.0) fillPercent = 100.0;

  // แสดงผลบนหน้าจอ LCD
  lcd.setCursor(0, 0);
  lcd.print("Trash: ");
  lcd.print((int)fillPercent);
  lcd.print("%      ");

  lcd.setCursor(0, 1);
  if (fillPercent >= ALERT_PERCENT) {
    lcd.print("Status: FULL!   ");
    // ส่งเสียงเตือน Buzzer เป็นจังหวะ
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    lcd.print("Status: Normal  ");
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(500);
}