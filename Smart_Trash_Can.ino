#include <Servo.h>
#include <LiquidCrystal_I2C.h>

Servo servo;
LiquidCrystal_I2C lcd(0x27,16,2);

void setup()
{
  pinMode(6,INPUT);
  pinMode(7,OUTPUT);
  digitalWrite(7,LOW);
  servo.attach(5);
  servo.write(0);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("	Starting	");
  lcd.setCursor(0,1);
  lcd.print("	SMART TRASH BIN	");
  delay(2000);
  lcd.clear();
}

void loop()
{
  digitalWrite(7,HIGH);
  delay(10);
  digitalWrite(7,LOW);
  int dur = pulseIn(6,HIGH);
  float dis = dur * 0.034/2;
  if(dis<20) {
    servo.write(90);
    lcd.setCursor(0,0);
    lcd.print("		OPEN		");
    lcd.setCursor(0,1);
    lcd.print("		LID OPENED		");
    delay(3000);
    servo.write(0);
  }
  else {
    servo.write(0);
    lcd.setCursor(0,0);
    lcd.print("		CLOSE		");
    lcd.setCursor(0,1);
    lcd.print("		LID CLOSED		");
  }
  delay(5);
}