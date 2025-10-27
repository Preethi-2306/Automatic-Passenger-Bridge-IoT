
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4); // Set the LCD address to 0x27 for a 16 chars and 2 line display




#define TRIG_PIN 8
#define ECHO_PIN 9
#define buz 13

#define in1 A0
#define in2 A1

#define ir1 5
#define ir2 6
#define ir3 7

#define track1 12
#define track2 11
#define track3 10

#define limit_1 A2
#define limit_2 A3

#define red 3
#define green 4

long duration;
float distance;

void setup()
{
  Serial.begin(9600);
  pinMode(buz, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in1, OUTPUT);

  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);

  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(ir3, INPUT);

  pinMode(limit_1, INPUT_PULLUP);
  pinMode(limit_2, INPUT_PULLUP);

  pinMode(track1, OUTPUT);
  pinMode(track2, OUTPUT);
  pinMode(track3, OUTPUT);
  digitalWrite(track1, HIGH); digitalWrite(track2, HIGH); digitalWrite(track3, HIGH);
  digitalWrite(red, LOW);
  digitalWrite(green, LOW);

  digitalWrite(buz, HIGH);
  lcd.init();     // initialize the LCD
  lcd.backlight(); // Turn on the blacklight and print a message.
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("       WELCOME");
  lcd.setCursor(0, 1);
  lcd.print("Automatic Passanger");
  lcd.setCursor(0, 2);
  lcd.print("Bridge Managment Sys");
  lcd.setCursor(0, 3);
  lcd.print("In Railway Station");
  delay(3000);
  digitalWrite(buz, LOW);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(green, HIGH);
  while (digitalRead(limit_2) == HIGH)
  {
    Open_();
  }
  Stop_();
  lcd.clear();
}
int cst = 0;
int ost = 0;
int blynk_st = 0;
void loop()
{

  int dis = get_distance();

  lcd.setCursor(0, 0);
  lcd.print("Distance:          ");
  lcd.setCursor(0, 0);
  lcd.print("Distance:" + String(dis) + " cm");

  if (dis < 10)
  {
   digitalWrite(track1, LOW);
    Serial.println("*Open,Train is arriving#");
    //digitalWrite(buz, HIGH); delay(1000);
    digitalWrite(green, LOW);
    digitalWrite(red, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Train is arriving...");
    lcd.setCursor(0, 2);
    lcd.print("Bridge will close...");
    //digitalWrite(buz, LOW);
  }
  else
  {
    digitalWrite(track1, HIGH);
    }
  if (digitalRead(ir1) == LOW)
  {
    Serial.println("*Closing,Train is arrivingm in 5Min#");
    digitalWrite(green, LOW);
    digitalWrite(red, HIGH);
    digitalWrite(track2, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Train arriving in 5m");
    lcd.setCursor(0, 2);
    lcd.print("Bridge Is Closig.");
    cst = 1;
  }
  else
  {
    digitalWrite(track2, HIGH);
  }

  if (digitalRead(ir2) == LOW)
  {
    Serial.println("*Closed,Train Arrived#");
    digitalWrite(green, LOW);
    digitalWrite(red, HIGH);
    digitalWrite(track3, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Train Arrived      ");
    lcd.setCursor(0, 2);
    lcd.print("Bridge Colsed     ");
  }
  else
  {
    digitalWrite(track3, HIGH);
  }

  if (digitalRead(ir3) == LOW)
  {
    digitalWrite(buz, HIGH); delay(500);
    Serial.println("*Open,Train Left#");
    digitalWrite(green, HIGH);
    digitalWrite(red, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Train Left         ");
    lcd.setCursor(0, 2);
    lcd.print("Bridge Is Opening..");
    digitalWrite(buz, LOW);
    ost = 1;
  }



  if (cst == 1)
  {
    if (digitalRead(limit_1) == HIGH)
    {

      Close_();
    }
    if (digitalRead(limit_1) == LOW)
    {
      lcd.setCursor(0, 2);
      lcd.print("Bridge Colsed     ");
      cst = 0;
      Stop_();
    }
  }
  if (ost == 1)
  {
    if (digitalRead(limit_2) == HIGH)
    {
      Open_();
    }
    if (digitalRead(limit_2) == LOW)
    {
      lcd.setCursor(0, 2);
      lcd.print("Bridge Opened      ");
      ost = 0;
      Stop_();
    }
  }
}

int get_distance()
{
  // Clear trig pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Trigger the pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time
  duration = pulseIn(ECHO_PIN, HIGH);

  // Calculate distance in cm
  distance = duration * 0.0343 / 2;

  // Print to Serial Monitor

  delay(500);
  return distance;
}

void Stop_()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
}

void Open_()
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
}

void Close_()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
}
