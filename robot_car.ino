
int f1 = 4;
int f2 = 6;
int b1 = 5;
int b2 = 7;
int u1 = 8;
int u2 = 9;
int d1 = 10;
int d2 = 11;

#include <SoftwareSerial.h>

SoftwareSerial Bluetooth(2, 3);

char val; // value variable is defined as a character value

void setup()
{
  Bluetooth.begin(9600);
  Serial.begin(9600);

  pinMode(f1, OUTPUT);
  pinMode(f2, OUTPUT);
  pinMode(b1, OUTPUT);
  pinMode(b2, OUTPUT);
  pinMode(u1, OUTPUT);
  pinMode(u2, OUTPUT);
  pinMode(d1, OUTPUT);
  pinMode(d2, OUTPUT);
}

void loop()
{
  char a = 0;

  if (Bluetooth.available())
  {
    val = Bluetooth.read();

    Serial.println(char(val));

    if (char(val) == 'F')
    {
      digitalWrite(f1, HIGH);
      digitalWrite(b1, LOW);
      digitalWrite(f2, HIGH);
      digitalWrite(b2, LOW);
    }
    else if (char(val) == 'B')
    {
      digitalWrite(f1, LOW);
      digitalWrite(b1, HIGH);
      digitalWrite(f2, LOW);
      digitalWrite(b2, HIGH);
    }
    else if (char(val) == 'L')
    {
      digitalWrite(f1, LOW);
      digitalWrite(b1, HIGH);
      digitalWrite(f2, HIGH);
      digitalWrite(b2, LOW);
    }
    else if (char(val) == 'R')
    {
      digitalWrite(f1, HIGH);
      digitalWrite(b1, LOW);
      digitalWrite(f2, LOW);
      digitalWrite(b2, HIGH);
    }

    /*
    else if (char(val) == 'Q')
    {
      digitalWrite(u1, HIGH);
      delay(1000);
      digitalWrite(u1, LOW);
      exit;
    }
    else if (char(val) == 'E')
    {
      digitalWrite(d1, HIGH);
      delay(1000);
      digitalWrite(d1, LOW);
      exit;
    }
    else if (char(val) == 'Z')
    {
      digitalWrite(u2, HIGH);
      delay(1000);
      digitalWrite(u2, LOW);
      exit;
    }
    else if (char(val) == 'C')
    {
      digitalWrite(d2, HIGH);
      delay(1000);
      digitalWrite(d2, LOW);
      exit;
    }
    */

    else if (char(val) == 'S')
    {
      digitalWrite(f1, LOW);
      digitalWrite(b1, LOW);
      digitalWrite(f2, LOW);
      digitalWrite(b2, LOW);
    }
  }
}
