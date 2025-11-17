/*
Name:		idk.ino
Created : 7 / 14 / 2023 11 : 32 : 09 AM
Author : user
*/

#include <math.h>
#include <Wire.h>
#include <RichShieldTM1637.h>
#include <RichShieldNTC.h>
#include <RichShieldPassiveBuzzer.h> 
#include <RichShieldLightSensor.h>
#include <RichShieldIRremote.h>
#include <RichShieldDHT.h>
#include <PCA9685.h>

#define NOTE_L1  262
#define NOTE_L2  294
#define NOTE_L3  330
#define NOTE_L4  349
#define NOTE_L5  392
#define NOTE_L6  440
#define NOTE_L7  494
#define NOTE_M1  523
#define NOTE_M2  587
#define NOTE_M3  659
#define NOTE_M4  698
#define NOTE_M5  784
#define NOTE_M6  880
#define NOTE_M7  988
#define NOTE_H1  1046
#define NOTE_H2  1175
#define NOTE_H3  1318
#define NOTE_H4  1397
#define NOTE_H5  1568
#define NOTE_H6  1760
#define NOTE_H7  1976

//jingle belle notes frequency 

#define NOTE_4E 330
#define NOTE_4G 392
#define NOTE_4C 261
#define NOTE_4D 294
#define NOTE_4F 349 

//musical notation of jingle bell
const static int jinglebell[] = {
NOTE_4E,NOTE_4E,NOTE_4E,                 //Bar 1
NOTE_4E,NOTE_4E,NOTE_4E,                 //Bar 2
NOTE_4E,NOTE_4G,NOTE_4C,NOTE_4D,         //Bar3
NOTE_4E,                                 //Bar 4
NOTE_4F,NOTE_4F,NOTE_4F,NOTE_4F,         //Bar 5
NOTE_4F,NOTE_4E,NOTE_4E,NOTE_4E,NOTE_4E, //Bar 6
NOTE_4E,NOTE_4D,NOTE_4D,NOTE_4E,         //Bar 7
NOTE_4D,NOTE_4G,                         //Bar 8
NOTE_4E,NOTE_4E,NOTE_4E,
NOTE_4E,NOTE_4E,NOTE_4E,
NOTE_4E,NOTE_4G,NOTE_4C,NOTE_4D,
NOTE_4E,
NOTE_4F,NOTE_4F,NOTE_4F,NOTE_4F,
NOTE_4F,NOTE_4E,NOTE_4E,NOTE_4E,NOTE_4E,
NOTE_4G,NOTE_4G,NOTE_4F,NOTE_4D,
NOTE_4C
};

////note duration of jingle bell, 2 is half a beat, 1 is a beat.
const static int tempo[] = {
2,2,4,                  //Bar1
2,2,4,                  //Bar2
2,2,3,1,                //Bar3
8,                      //Bar4
2,2,3,1,                //Bar5
2,2,2,1,1,              //Bar6
2,2,2,2,                //Bar7
4,4,                    //Bar8
2,2,4,                  //Bar9
2,2,4,                  //Bar10
2,2,3,1,                //Bar11
8,                      //Bar12
2,2,3,1,                //Bar13
2,2,2,1,1,              //Bar14
2,2,2,2,                //Bar15
8                       //Bar16
};

//For light sensor 
#define LIGHTSENSOR_PIN A2//SIG pin of Rocker Switch module connect to A0 of IO Shield, that is pin A2 of OPEN-SMART UNO R3
LightSensor lightsensor(LIGHTSENSOR_PIN);

//For lights 
#define LED_RED 4 //The red Led is connected to Digital Pin 4 of Arduino Uno
#define LED_GREEN 5 //The green Led is connected to Digital Pin 5 of Arduino Uno
#define LED_BLUE 6 //The blue Led is connected to Digital Pin 6 of Arduino Uno
#define LED_YELLOW 7 //The yellow Led is connected to Digital Pin 7 of Arduino Uno

//For Button 
#define BUTTONK1 8 
#define BUTTONK2 9

//For temperature 
#define NTC_PIN A1 //SIG pin of NTC module connect to A1 of IO Shield, that is pin A1 of OPEN-SMART UNO R3
NTC temper(NTC_PIN);
#define CLK 10//CLK of the TM1637 IC connect to D10 of OPEN-SMART UNO R3
#define DIO 11//DIO of the TM1637 IC connect to D11 of OPEN-SMART UNO R3
TM1637 disp(CLK, DIO);

//For remote control buttons
#define RECV_PIN 2 /*the SIG pin of Infrared Receiver is connected with D2 of
OPEN-SMART UNO R3*/
IRrecv IR(RECV_PIN); //Create IRrecvtype type object IR and initialise the IR receiver pin to pin 2

// For temperature and humidity sensor
DHT dht;

//For camera
#define KNOB_PIN A0
PCA9685 pwmController(Wire);
PCA9685_ServoEval pwmServo1;

//Buzzer 
#define PassiveBuzzerPin 3
PassiveBuzzer buz(PassiveBuzzerPin);

//Define functions
int temperature = 25, roomTemperature, i = 0, num = -1, clickTime = 0, knobValue, degree, functionIsRunning = 0;
int currentState = 0;
double t, h;
void modeSelection(int num);
void airCon(void);
void airconTemperature(void);
void sing(void);
void sing1(void);
void light(void);
void smartDoorbell(void);
void burglaralarmsystem(void);
void washingmachine(void);
void FireAlarm(void);
#define number1 1

// the loop function runs over and over again until power down or reset
void loop() 
{
	washingmachine();
}
void setup()
{
	pinMode(LED_RED, OUTPUT);
	pinMode(LED_GREEN, OUTPUT);
	pinMode(LED_BLUE, OUTPUT);
	pinMode(LED_YELLOW, OUTPUT);

	//For Buttons 
	pinMode(BUTTONK1, INPUT_PULLUP); // sets pin8 as input with INPUT_PULLUP mode.
	pinMode(BUTTONK2, INPUT_PULLUP);
	Serial.begin(9600); // open serial port, set data rate to 9600 bps

	//For Dispaly temp
	disp.init();//The initialization of the display

	//For remote controller
	IR.enableIRIn(); ; // IR object calls IRrecv class member function, enableIRIn() to start the receiver

	//For temperature and humidity sensor
	dht.begin();

	//For camera
	pwmController.resetDevices(); //Reset camera
	pwmController.init();
	pwmController.setPWMFreqServo(); //Frequency set to 50Hz by default
	pwmController.setChannelPWM(0, pwmServo1.pwmForAngle(-10));
	pwmController.setChannelPWM(1, pwmServo1.pwmForAngle(0));
}

void washingmachine()
{
	char washingmachineword[5];

	if (digitalRead(BUTTONK1) == 0)
	{
		switch (currentState)
		{
		case 0: //Ideal
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, LOW);
			digitalWrite(6, LOW);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is Ideal,ready to use");
			strcpy(washingmachineword, "IDL");

			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}
			currentState = 1; //Filling
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			disp.display(0);
			break;
		case 1: //Filling
			buz.playTone(2500, 50);
			//currentState++;
			// Simulate filling by turning on the filling LED
			//disp.display(1);
			digitalWrite(4, HIGH);
			digitalWrite(5, LOW);
			digitalWrite(6, LOW);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is filling up with water");
			strcpy(washingmachineword, "Fill");
			disp.display(number1);
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}
			// Add code here to control a water pump or valve to fill the machine with water
			// Wait until the machine is filled (you can use delay or better yet, non-blocking code)
			currentState = 2; //Agitating
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		case 2: //Agitating
			// Simulate agitation by turning on the agitating LED and motor
			//disp.display(2);
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, HIGH);
			digitalWrite(6, LOW);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is agitating");
			strcpy(washingmachineword, "AGT");
			disp.display(2);
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}			// Add code here to control the motor to agitate the clothes
			// Wait for the agitation cycle to complete
			currentState = 3; //Draining
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		case 3: //Draining
			// Simulate draining by turning on the draining LED and controlling a drain pump
			//disp.display(3);
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, LOW);
			digitalWrite(6, HIGH);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is Draining its water");
			strcpy(washingmachineword, "DRN");
			disp.display(3);
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}			// Add code here to control a drain pump or valve to drain the water
			// Wait until draining is complete
			currentState = 4; //Spinning
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		case 4: //Spinning
			// Simulate spinning by turning on the spinning LED and motor
			//disp.display(4);
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, LOW);
			digitalWrite(6, LOW);
			digitalWrite(7, HIGH);
			Serial.println("The washingmachine is Spining it dry");
			strcpy(washingmachineword, "SPIN");
			disp.display(4);
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}
			// Add code here to control the motor to spin the clothes
			// Wait for the spinning cycle to complete
			currentState = 0;
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		default:
			buz.playTone(2500, 50);
			Serial.println("Something wrong going back to ideal state");
			strcpy(washingmachineword, "IDL");
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}
			currentState = 0;
			break;
		}
	}
	delay(100);
}
