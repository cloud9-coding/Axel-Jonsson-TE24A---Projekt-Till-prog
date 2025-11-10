/*
* Name: PROJECT
* Author: Axel Jonsson
* Date: 2025-11-10
* Description: This project uses a ds3231 to measure time and displays the time to an 1306 oled display, 
* Further, it measures temprature with ds3231 and displays a mapped value to a 9g-servo-motor and displays the time on a 24 led ring.
*/

// Include Libraries
#include <RTClib.h>
#include <Wire.h>
#include <Servo.h>
#include "U8glib.h"
#include <Adafruit_NeoPixel.h>

#define LED_PIN 2 // Sätt led ringen till pin 24 
#define LED_COUNT 24 // Nummren leds på ringen 

byte adr = 0x08; 
byte num = 0x00;

int i = 0; // Initierar i
Servo myservo; // Initierar servon 

int potpin = 9;   
int last_second_led = -1;

RTC_DS3231 rtc;
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK); // Inititerar skärmen - inställningar 
Adafruit_NeoPixel ring(LED_COUNT, LED_PIN, NEO_RGBW + NEO_KHZ800); // Fixar led ringen



void neoPixelClock(DateTime now); // Gör funktionen neopixelclock
String getTime(DateTime now); 


void setup() { // Själva starten, därav namnet "setup"
  ring.begin();    // Starar ring        
  ring.show();        
  ring.setBrightness(50); // Ställer in intensiteten på leds 

  Serial.begin(9600); // Startar serial monitorn
  Wire.begin(); // Startar wire

  rtc.begin();  // Startar rtc modulen 



  myservo.attach(9); // Setter servon till pin 9 

  if (!rtc.begin()) {  // Kollar om rtc är inkopplad, om inte så displayar den "Couldnt fint RTC" på serial monitorn 
    Serial.println("Couldn't find RTC"); 
    while (1); 
  }

  
}




void loop() {  
  DateTime now = rtc.now();  // Sätter att Datetime now är lika med rtc.now ( Alltså tiden tagen från rtc modulen)

  String tempStr = getTemp(); // Temperaturen görs till en string för oled skärmen
  
  String timeStr = getTime(now); // -||- ända skillnaden är att det är tiden 
  
  oledWrite(timeStr, tempStr);

  neoPixelClock(now); // kallar på neopixel funktionen 

  servoWrite(getRawTemp()); // Skriver ut tempen till servon
  
  Serial.println(timeStr + " | " + tempStr); // Printar tiden o tempen till serial monitorn

  delay(200);  // Bara en delay 
}


String getTime(DateTime now) { // Funktion för getTime 

  char timeStr[9]; //  SKapar en array med 9 värden
  sprintf(timeStr, "%02d:%02d:%02d", now.hour(), now.minute(), now.second()); // 
  return String(timeStr); //returnerar en string
  
}

void neoPixelClock(DateTime now) { // Själva neopixel funktionen
  int current_second = now.second();
  
 
  int current_led_index = (current_second * LED_COUNT) / 60; // Fixar att current led index är den nuvarande sekunden * led count ( 24 ) dividerat med 60. 

  if (current_led_index != last_second_led) { // Kollar om den nuvarande led index inte är den gamla sekunden 
    
    if (last_second_led != -1) { 
      ring.setPixelColor(last_second_led, ring.Color(0, 0, 0)); 
    }


    ring.setPixelColor(current_led_index, ring.Color(0, 0, 255, 0)); // sätter den nuvarande led indexen till blå 
    
    ring.show();

    last_second_led = current_led_index; // sätter att last second led är current
  }
}


String getTemp() { // Funktionen för temp 

  float temp = getRawTemp(); 

  return String(temp, 1);  

}

float getRawTemp() { // Tar den rå tempen 
  return rtc.getTemperature();
}




void oledWrite(String timeText, String tempText) { // Skriver ut till oled skärmen 

  String tempDisplay = tempText + " Grader"; // Gör en string 

  u8g.firstPage(); 

  do {
    u8g.setFont(u8g_font_fub14);  // Sätter fonten för skärmen 

    u8g.drawStr(0, 20, timeText.c_str());  // Skriver ut tiden till oledskärmen

    u8g.drawStr(0, 40, tempDisplay.c_str()); // Skriver ut tempen till oledskärmen 
    
  } while ( u8g.nextPage() );
}



void servoWrite(float value) { // Funktionen för servon

  float minTemp = 10.0; // Minimala tempen 
  float maxTemp = 40.0; // Maximala tempen 


  int servovinkel = map((int)value, (int)minTemp, (int)maxTemp, 0, 179);  // Mapar servovinkeln 

  servovinkel = constrain(servovinkel, 0, 179); 

  myservo.write(servovinkel); // Skriver värdet på servovinkeln till servon
}