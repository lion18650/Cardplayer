#include <Arduino.h>
#include <SD.h>
#include <SPIFFS.h>
#include <M5GFX.h>
#include "M5Cardputer.h"

int frame = 1;               
int totalFrames = 120;       
String folder = "/mrbs";       
int videoX = 0;         
int videoY = 0;          
int videoW = 240;        
int videoH = 135;   
int fps = 12;                 
unsigned long frameInterval;  
unsigned long lastFrameTime = 0;

M5GFX display;



void setup()
{
 display.begin();
 SD.begin();
 frameInterval = 1000 / fps;
}

void loop(){
 unsigned long now = millis();

 if (now - lastFrameTime >= frameInterval) {
   lastFrameTime = now;
     char filename[32];
     sprintf(filename, "%s/output_%04d.jpg", folder.c_str(), frame);
    
     display.drawJpgFile(
     SD,          // file object
     filename,    // path
     videoX,      // x
     videoY,      // y
     videoW,      // maxWidth
     videoH       // maxHeight

     );
   frame++;

   if (frame > totalFrames) {
     frame = 1; 
   }
 }
}


