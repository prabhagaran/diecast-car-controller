/*
   SimpleReceiver.cpp

   Demonstrates receiving ONLY NEC protocol IR codes with IRremote
   If no protocol is defined, all protocols (except Bang&Olufsen) are active.

    This file is part of Arduino-IRremote https://github.com/Arduino-IRremote/Arduino-IRremote.

 ************************************************************************************
   MIT License

   Copyright (c) 2020-2023 Armin Joachimsmeyer

   Permission is hereby granted, free of charge, to any person obtaining a copy
   of this software and associated documentation files (the "Software"), to deal
   in the Software without restriction, including without limitation the rights
   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
   copies of the Software, and to permit persons to whom the Software is furnished
   to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in all
   copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
   INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
   PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
   HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
   CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
   OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

 ************************************************************************************
*/

/*
   Specify which protocol(s) should be used for decoding.
   If no protocol is defined, all protocols (except Bang&Olufsen) are active.
   This must be done before the #include <IRremote.hpp>
*/


#define DECODE_NEC          // Includes Apple and Onkyo. To enable all protocols , just comment/disable this line.
#include <Arduino.h>
#include <statusLED.h>
#include <Servo.h>

statusLED headLight(false);
statusLED indicatorL(false);
statusLED indicatorR(false);
statusLED fogLight(false);
statusLED brakeLight(false);
statusLED backLight(false);
statusLED beacon(false);

Servo ESC;

bool RindicatorState = false;
bool LindicatorState = false;
bool Hazard =  false;
byte HeadlightState = 0;
bool h_flag =  false;
bool Interior_Light =  false;
bool Brake_Light =  false;
bool Back_Light =  false;
bool engineSound =  false;

int en = 1500;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200;  // 200 milliseconds debounce delay


/*
   This include defines the actual pin number for pins like IR_RECEIVE_PIN, IR_SEND_PIN for many different boards and architectures
*/
#include "PinDefinitionsAndMore.h"
#include <IRremote.hpp> // include the library

void setup() {
  Serial.begin(115200);
  while (!Serial)
    ; // Wait for Serial to become available. Is optimized away for some cores.

  // Just to know which program is running on my Arduino
  Serial.println(F("START " __FILE__ " from " __DATE__ "\r\nUsing library version " VERSION_IRREMOTE));

  // Start the receiver and if not 3. parameter specified, take LED_BUILTIN pin from the internal boards definition as default feedback LED
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  Serial.print(F("Ready to receive IR signals of protocols: "));
  printActiveIRProtocols(&Serial);
  Serial.println(F("at pin " STR(IR_RECEIVE_PIN)));

  headLight.begin(5);
  indicatorL.begin(3);
  indicatorR.begin(4);
  fogLight.begin(6);
  brakeLight.begin(7);
  backLight.begin(8);
  //beacon.begin(9);
  ESC.attach(9);

  ESC.writeMicroseconds(1500);
}

void loop() {
  /*
     Check if received data is available and if yes, try to decode it.
     Decoded result is in the IrReceiver.decodedIRData structure.

     E.g. command is in IrReceiver.decodedIRData.command
     address is in command is in IrReceiver.decodedIRData.address
     and up to 32 bit raw data in IrReceiver.decodedIRData.decodedRawData
  */
  if (IrReceiver.decode()) {

    /*
       Print a summary of received data
    */
    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      Serial.println(F("Received noise or an unknown (or not yet enabled) protocol"));
      // We have an unknown protocol here, print extended info
      IrReceiver.printIRResultRawFormatted(&Serial, true);
      IrReceiver.resume(); // Do it here, to preserve raw data for printing with printIRResultRawFormatted()
    } else {
      IrReceiver.resume(); // Early enable receiving of the next IR frame
      IrReceiver.printIRResultShort(&Serial);
      IrReceiver.printIRSendUsage(&Serial);
    }
    Serial.println();

    /*
       Finally, check the received data and perform actions according to the received command
    */
    if ((millis() - lastDebounceTime > debounceDelay)) {
      if (IrReceiver.decodedIRData.command == 0x18) {  // Example button code for LED 1
        Hazard = true;
        RindicatorState =  false;
        LindicatorState = false;

      } else if (IrReceiver.decodedIRData.command == 0x52) {  // Example button code for LED 2
        RindicatorState =  false;
        LindicatorState = false;
        Hazard =  false;
      } else if (IrReceiver.decodedIRData.command == 0x8) {  // Example button code for LED 3
        LindicatorState = true;
        RindicatorState =  false;
        Hazard =  false;

      } else if (IrReceiver.decodedIRData.command == 0x5A) {  // Example button code for LED 4
        RindicatorState = true;
        LindicatorState = false;
        Hazard =  false;
      } else if (IrReceiver.decodedIRData.command == 0x45) {  // Example button code for LED 5
        HeadlightState = HeadlightState + 1;
        if ( HeadlightState >= 3)
        {
          HeadlightState = 0;
        }
        Serial.println( HeadlightState);
      }
      else if (IrReceiver.decodedIRData.command == 0x46) {  // Example button code for LED 5
        Interior_Light = !Interior_Light;
      }
      else if (IrReceiver.decodedIRData.command == 0x47) {  // Example button code for LED 5
        Brake_Light = !Brake_Light;
      }
      else if (IrReceiver.decodedIRData.command == 0x44) {  // Example button code for LED 5
        Back_Light = !Back_Light;
      }
      else if (IrReceiver.decodedIRData.command == 0x1C) {  // Example button code for LED 5
        engineSound = !engineSound;
      }
      lastDebounceTime = millis();  // Update the debounce timer
    }

  }
  if (RindicatorState == 1)
  {

    indicatorR.flash(375, 375, 0, 0);
    LindicatorState =  false;
    indicatorL.off();
    h_flag = true;

  }
  if (LindicatorState == 1)
  {

    indicatorL.flash(375, 375, 0, 0);
    RindicatorState =  false;
    indicatorR.off();
    h_flag = true;

  }
  if (Hazard  == 1)
  {
    if (h_flag)
    {
      indicatorL.off();
      indicatorR.off();
      h_flag = 0;
    }
    indicatorL.flash(375, 375, 0, 0);
    indicatorR.flash(375, 375, 0, 0);
  }

  if (HeadlightState == 1)
  {
    headLight.pwm(20);
  }
  if (HeadlightState == 2)
  {
    headLight.pwm(200);
  }
  if (HeadlightState == 0)
  {
    headLight.off();
  }
  if (Interior_Light)
  {
    fogLight.on();
  }
  else
  {
    fogLight.off();
  }
  if (Brake_Light)
  {
    brakeLight.on();
  }
  else
  {
    brakeLight.off();
  }
  if (Back_Light)
  {
    backLight.on();
  }
  else
  {
    backLight.off();
  }

  if (Hazard == 0 && RindicatorState == 0 && LindicatorState == 0)
  {
    indicatorL.off();
    indicatorR.off();
  }

  if(engineSound)
  {
    en = en+100;
    if(en == 2000)
    {
      en =  1500;
    }
     ESC.writeMicroseconds(en);
  }
  else
  {
    ESC.writeMicroseconds(1500);
  }


}
