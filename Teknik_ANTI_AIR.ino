/*
* Name: Teknik - Anti Air System 
* Author: Axel Jonsson
* Date: 2026 / 01 / 26 
* Description: Detta projekt inkluderar ett anti air system, som har en oled skärm och en ultraljuds sensor som skannar efter objekt med olika parametrar som bestämmer dess vilkor,  
* när den väl hittar något så skriver den ut detta till skärmen och stannar, sen fortsätter den och skannar vidare tills att den hittar något igen. 
*/

#include <Servo.h>
#include "U8glib.h"

const int trigPin = 6; //Input för Sensorn 
const int echoPin = 5; // Också Input för sensorn 
const int oledLength = 128; // Standard längd för vår oled skärm 

long duration; // Tiden det tar för ljudet från snesorn att åka
int distance; // Den uträknade distansen i cm 
int calculateDistance(); // Initierar calculatedistance
bool objectFound = false; // Sätter object found till false så den inte är fast så fort den startar
int foundAngle = 0; // Initierar vinkeln som objectet hittades, men eftersom den den söker mellan 15* och 165* så gör den inget

U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK); // Skärmen kräver detta / initiera skärmen 

Servo myServo;  // Initiera Servon 

void setup() {
  pinMode(trigPin, OUTPUT);  // Sätter trigpin till output
  pinMode(echoPin, INPUT);  // Sätter echopin till input 
  Serial.begin(9600); // Startar serialmonitorn 
  myServo.attach(7); // Sätter servon till pin 7 
}

void loop() {
  
  
  if (objectFound) { // om ett objekt är hittat, stoppa och visa det som är nedan
    myServo.write(foundAngle); // Skriv ut den anglen som objektet hittades på till servon
    drawAngleScreen(foundAngle); // --II-- till skärmen 
    delay(2000); // Delay så den tittar i 2 sekunder o
    objectFound = false; // resettar till false, så den fortsätter
  }


  for (int i = 15; i <= 165; i++) {
    myServo.write(i); // Flyttar Servon till anglen ( i ), så den "scannar"
    delay(30); // Basicly hastigheten som den "scannar" 
    distance = calculateDistance();  // Mät distansen
    
    if (distance < 20) { // Om något är närmare än 20cm
      foundAngle = i; // Skriv att foundangle nu är i 
      objectFound = true; // Byt obejct found till true 
      break; // Stoppa for loopen
    }
    
    Serial.println(i); // Skicka allt detta till skärmen 
    Serial.println(distance);  
    drawDistanceScreen(distance);
  }

  if (objectFound) return;


  for (int i = 165; i > 15; i--) {  // Samma fast bakåt, lite snabbare, så den resettar tillbaka fort
    myServo.write(i);
    delay(10);
    distance = calculateDistance();
    
    if (distance < 20) {
      foundAngle = i; 
      objectFound = true; 
      break; 
    }
    
    Serial.println(i);
    Serial.println(distance);
    drawDistanceScreen(distance);
  }
  
  if (objectFound) return;
  
}
 
int calculateDistance() { // Initierar funktionen som kalkylerar distansen

  digitalWrite(trigPin, LOW); // "Clearar" trig pin:en
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10); // Skickar impulser med ett 10 ms delay 
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);  // Räkna ut hur länge ljudet från sensorn åker fram o tillbaks 
  distance = duration * 0.034 / 2; // Konvertera tid till cm 
  return distance;
}

void drawAngleScreen(int angle) { // Skärmens kod om den hittar ett objekt
  u8g.firstPage();  // Startar själva "Draw" funktionen 
  char angleStr[16]; 
  
  sprintf(angleStr, "%d degrees", angle); // Formaterar texten 
  
  do {
    u8g.setFont(u8g_font_unifont); 
    u8g.drawStr(0, 16, "OBJECT DETECTED**"); 
    u8g.drawStr(0, 32, "Angle:"); 
    u8g.drawStr(0, 48, angleStr); 
    
  } while ( u8g.nextPage() ); // loopar tills skärmen är klar 
}

void drawDistanceScreen(int currentDistance) {  // Skärmens kod medans den inte har hittat något 
  u8g.firstPage();  // --II-- 
  char distStr[16];    
  
  sprintf(distStr, "%d cm", currentDistance);
  
  do {
    u8g.setFont(u8g_font_unifont); // Use a standard legible font
    u8g.drawStr(0, 16, "Distance:"); 
    // Display the calculated distance value
    u8g.drawStr(0, 32, distStr); 
    
  } while ( u8g.nextPage() ); --II--
}
