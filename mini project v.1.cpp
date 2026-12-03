#include <Wire.h>
#include <LiquidCrystal_PCF8574.h>

// 1. แก้ไขการประกาศตัวแปรจอให้ตรงกับไลบรารี LiquidCrystal_PCF8574
LiquidCrystal_PCF8574 lcd(0x27); // หากจอไม่ติด ให้ลองเปลี่ยน 0x27 เป็น 0x3F

// กำหนดขาตามแผนผังวงจรในภาพ
#define TRIG_PIN 5   // ขา G5 ต่อกับ Trig
#define ECHO_PIN 18  // ขา G18 ต่อกับ Echo

// สร้างตัวอักษรภาษาไทย (Custom Characters 5x8 พิกเซล) สำหรับคำว่า "ขยะใกล้เต็ม"
byte char_KhoKhai[8]  = {0x19, 0x15, 0x15, 0x11, 0x11, 0x11, 0x1F, 0x00}; // ข
byte char_YoYak[8]    = {0x1E, 0x02, 0x0E, 0x10, 0x10, 0x10, 0x1F, 0x00}; // ย
byte char_SaraA[8]    = {0x00, 0x1B, 0x0A, 0x0A, 0x1B, 0x0A, 0x0A, 0x00}; // ะ
byte char_MaiMalai[8] = {0x0E, 0x12, 0x04, 0x04, 0x04, 0x04, 0x04, 0x00}; // ไ
byte char_KoKai[8]    = {0x0E, 0x11, 0x09, 0x11, 0x11, 0x11, 0x11, 0x00}; // ก
byte char_LoLing[8]   = {0x0E, 0x11, 0x15, 0x19, 0x11, 0x11, 0x11, 0x00}; // ล้
byte char_SaraE[8]    = {0x00, 0x00, 0x04, 0x04, 0x04, 0x04, 0x0C, 0x00}; // เ
byte char_ToTao[8]    = {0x0E, 0x15, 0x11, 0x11, 0x11, 0x11, 0x11, 0x00}; // เต็

bool isWarningShown = false;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // 2. แก้ไขคำสั่งเริ่มต้นจอและปิดไฟพื้นหลังสำหรับ LiquidCrystal_PCF8574
  lcd.begin(16, 2);       // กำหนดขนาดจอ 16 ตัวอักษร 2 บรรทัด
  lcd.clear();
  lcd.setBacklight(0);    // 0 = ปิดไฟพื้นหลังหน้าจอ (เริ่มต้นให้มืดสนิท)

  // บันทึกตัวอักษรไทยลงหน่วยความจำจอ LCD (ช่อง 0-7)
  lcd.createChar(0, char_KhoKhai);
  lcd.createChar(1, char_YoYak);
  lcd.createChar(2, char_SaraA);
  lcd.createChar(3, char_MaiMalai);
  lcd.createChar(4, char_KoKai);
  lcd.createChar(5, char_LoLing);
  lcd.createChar(6, char_SaraE);
  lcd.createChar(7, char_ToTao);
}

void loop() {
  // สั่งเซนเซอร์ยิงคลื่นอัลตราโซนิก
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // รับค่าเวลาที่คลื่นสะท้อนกลับ
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // คำนวณระยะห่างเป็นเซนติเมตร (cm)
  float distanceCm = (duration * 0.0343) / 2.0;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  // เงื่อนไข: ขยะห่างจากเซนเซอร์ 1 - 5 cm ให้แจ้งเตือน
  if (distanceCm >= 1.0 && distanceCm <= 5.0) {
    if (!isWarningShown) {
      lcd.setBacklight(255); // 255 = เปิดไฟหน้าจอ LCD สว่างสุด
      lcd.clear();
      lcd.setCursor(3, 0);

      // พิมพ์คำว่า "ขยะใกล้เต็ม"
      lcd.write(byte(0));    // ข
      lcd.write(byte(1));    // ย
      lcd.write(byte(2));    // ะ
      lcd.write(byte(3));    // ไ
      lcd.write(byte(4));    // ก
      lcd.write(byte(5));    // ล้
      lcd.write(byte(6));    // เ
      lcd.write(byte(7));    // เต็
      lcd.print("W");        // ตัว W แทน ม.ม้า

      isWarningShown = true;
    }
  } 
  // เงื่อนไข: ไกลกว่า 5 cm ไม่ต้องขึ้นอะไรบนหน้าจอ
  else {
    if (isWarningShown) {
      lcd.clear();
      lcd.setBacklight(0);   // 0 = ปิดไฟพื้นหลังหน้าจอให้มืดสนิท
      isWarningShown = false;
    }
  }

  delay(300);
}