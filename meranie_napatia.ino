#include <SPI.h>
#include <SD.h>

File myFile;

// change this to match your SD shield or module;
const int chipSelect = 10;
float counter;
//sd
#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;

char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
//hodinky

#include <U8x8lib.h>
char cstr [16];
U8X8_SH1106_128X64_NONAME_HW_I2C u8x8(U8X8_PIN_NONE);

//display

#include <Adafruit_ADS1X15.h>
#include <Wire.h>

 
Adafruit_ADS1115 ads;
const float multiplier = 0.125F;
//merac
void setup()
{
  Serial.println(F("Initialize System"));
  u8x8.begin();
  //display
 Serial.begin(9600);
  delay(3000); // wait for console opening

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, lets set the time!");
  
  // Comment out below lines once you set the date & time.
    // Following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  
    // Following line sets the RTC with an explicit date & time
    // for example to set January 27 2017 at 12:56 you would call:
    // rtc.adjust(DateTime(2017, 1, 27, 12, 56, 0));
  }
  //hodinky
  ads.setGain(GAIN_ONE);
Serial.begin(9600); 
ads.begin();
//merac
  
  
  Serial.begin(9600);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo only
  }


  Serial.print("Initializing SD card...");

  if (!SD.begin()) {
    Serial.println("initialization failed!");
    return;
  }
  Serial.println("initialization done.");

  // open the file. note that only one file can be open at a time,
  // so you have to close this one before opening another.






//program

 DateTime now = rtc.now();
  
  myFile = SD.open("test.txt", FILE_WRITE);

  // if the file opened okay, write to it:
  if (myFile) {
    Serial.print("Writing to test.txt...");
    myFile.println(now.year(), DEC);
    // close the file:
    myFile.close();
    Serial.println("done.");
  } else {
    // if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }
  
  u8x8.setPowerSave(0);
  u8x8.setFont(u8x8_font_chroma48medium8_r);
  u8x8.setFlipMode(0);
  u8x8.drawString(0, 0, "cakam");

}


void loop()
{
 int16_t adc1;
 
  
  adc1 = ads.readADC_SingleEnded(1);//nacitanie napatia
  Serial.print("AIN1: "); Serial.println(adc1 * multiplier);
  Serial.println(" "); 
  
  DateTime now = rtc.now();//nacitanie casu
  counter=adc1 * multiplier;
  myFile = SD.open("test.txt", FILE_WRITE);//otvorenie sd
   if (myFile) {
    Serial.print("Writing to test.txt...");
    myFile.print(now.year(), DEC);
    myFile.print("/");
    myFile.print(now.month(), DEC);
    myFile.print("/");
    myFile.print(now.day(), DEC);
    myFile.print("/");
    myFile.print(now.hour(), DEC);
    myFile.print(":");
    myFile.print(now.minute(), DEC); //zapisanie casu na sd
    myFile.print(" voltage:");
    myFile.print(adc1 * multiplier); //zapisanie napatia na sd
    myFile.println();
    myFile.close();//zatvorenie sd
    Serial.print("done.");
  } else {
    // if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }
  u8x8.drawString(0, 0, String(counter).c_str());//vykreslenie na display
  delay(1000);
   
}
