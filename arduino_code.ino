#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gate;

const int trigPin = 9;
const int echoPin = 10;

int carCount = 0;   // counter

void setup() {
  lcd.init();
  lcd.backlight();

  gate.attach(6);
  gate.write(0); // gate closed

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.clear();
  lcd.print("Cars: 0");
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  long d = getDistance();

  if (d < 20) {
    carCount++;                   // increase count
    lcd.clear();
    lcd.print("Cars: ");
    lcd.print(carCount);

    gate.write(90);               // open gate
    delay(2000);                  // wait for car to pass
    gate.write(0);                // close gate

    delay(1500); // extra wait so same car doesn’t double count
  }

  delay(200);
}
