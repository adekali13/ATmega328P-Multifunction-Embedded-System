/////////// #include
#include <LiquidCrystal.h>
#include <DHT.h>
#include "DHT.h"
#include <MPU6050_tockn.h>
#include <Wire.h>

////////////////////// #define
#define ldr A0
#define pot A1
#define bp 1
#define trig A2
#define echo A3
/////////////////////
#define DHTPIN 8       // define the pin for the DHT11 sensor
#define DHTTYPE DHT11  // define the type of DHT sensor (DHT11 or DHT22)
////////////////////
#define buttonPin 0
#define EN 3
#define in1 4
#define in2 5

////////////////////////// prototype fonction
const int rs = 13, en = 12, d4 = 11, d5 = 10, d6 = 9, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
DHT dht(DHTPIN, DHTTYPE);
MPU6050 mpu6050(Wire);

/////////////////// variable
const unsigned long updateInterval = 2000;  // update the display every 2 seconds
unsigned long lastUpdate = 0;
unsigned long lastUpdate1 = 0;
long x = 0;
int d = 0;
unsigned long t = 0, dur = 0;

// Définition des états du bouton
int buttonState = 0;
int lastButtonState = 0;

// Définition des états des sous-programmes
int programState = 0;
//////////////////////////////////
unsigned long previousMillis = 0;  // temps précédent en millisecondes
int speed = 0;
int direction = 0;
float mpy,mpx;
int etatbp=0;

void setup() {
  // put your setup code here, to run once:
  /////////pinMode
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ldr,INPUT);  
  //////////////
  dht.begin();
  lcd.clear();
  lcd.begin(16, 2);
  /////////////////


  lcd.print("   CARTE   ");
  lcd.setCursor(0, 1);
  lcd.print("  MULTI FONCTION ");
  delay(1500);
  t = millis();

 pinMode(in1,OUTPUT);
 pinMode(in2,OUTPUT);
 pinMode(EN,OUTPUT);
 pinMode(pot,INPUT);
 pinMode(bp,INPUT_PULLUP);


  Wire.begin();
  mpu6050.begin();
  // mpu6050.calcGyroOffsets(true);
  mpu6050.setGyroOffsets(-4.03, 3.09, 3.15);
  mpu6050.update();
  mpy = mpu6050.getAngleY();
  mpx =mpu6050.getAngleX();
}


void loop() {
   
  buttonState = digitalRead(buttonPin);

  // Vérification si le bouton a été pressé
  if (buttonState != lastButtonState) {
    delay(50);  // Éviter les rebonds
    if (buttonState == LOW) {
      programState = (programState + 1) % 5;  // Inverser l'état des sous-programmes
    }
  }

  // Exécution des sous-programmes
  if (programState == 0) {
    subProgram1();
  } else if (programState == 1) {
    subProgram2();
  } else if (programState == 2) {
    subProgram3();
   
   } else if (programState == 3) {
     subProgram4();

   } else if (programState == 4) {
     subProgram5();
   }
   
  

  // Mise à jour de l'état du bouton
  lastButtonState = buttonState;
}

// Définition des sous-programmes
void subProgram1() {
  d2dht();
}

void subProgram2() {

  diss();
}
void subProgram3() {

  gyr();
}
void subProgram4() {
  lummm();
}
void subProgram5() {
  mott();
}
