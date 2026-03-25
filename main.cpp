#include "mbed.h" 

#include "arm_book_lib.h" 

 
UnbufferedSerial uartUsb(USBTX, USBRX, 115200); 

AnalogIn potentiometer(A0); 

AnalogIn lm35(A2);

DigitalInOut sirenPin(PE_10);

DigitalIn mq2(PE_12);

float lm35Reading = 0.0; 

float lm35TempC = 0.0; 

float potentiometerReading = 0.0; 

float Threshold = 0.0; 


//scaling formula for LM35  
float analogReadingScaledWithTheLM35Formula(float analogReading){ 
return analogReading * 330.0; 
} 

//(threshold from 0-100  
float potentiometerValue( float analogValue){ 
return analogValue * 100.0f; 
} 

//function to send a message to the serial monitor 
void pcSerialComStringWrite(const char* str){ 
uartUsb.write(str,strlen(str)); 
} 

int main() 
{ 

sirenPin.mode(OpenDrain); 
sirenPin.input(); 

while(true){ 
//continuous reading of sensors 
potentiometerReading = potentiometer.read(); 
lm35Reading = lm35.read(); 

lm35TempC = analogReadingScaledWithTheLM35Formula(lm35Reading); 

//adjust threshold dynamically 0-100  
Threshold = potentiometerValue(potentiometerReading); 

//evaluate sensor data  
bool tempWarning = (lm35TempC<Threshold);
bool gasWarning = (!mq2); 
 
//if either warning is triggered  
if (tempWarning || gasWarning){ 
sirenPin.output(); 
sirenPin = LOW; 

if (tempWarning){ 
pcSerialComStringWrite("Buzzer ON-Cause: Temperature\r\n"); 
}

if (gasWarning){ 
pcSerialComStringWrite("Buzzer ON-Cause: Gas\r\n"); 
} 
}else{ 
sirenPin.input(); 

char liveReading[100];
sprintf(liveReading,"System Normal: Temperature: %.1f °C, threshold: %.1f\r\n", lm35TempC, Threshold); 
pcSerialComStringWrite(liveReading); 
} 

delay(200); 
} 
} 