/*
This code is owned by Ng Zhi Yang and Yosuke Nakashima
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
const static int8_t tempo[] = {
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
int temperature = 25, roomTemperature, i = 0, num = -1, clickTime = 0, knobValue, degree, functionIsRunning = 0, panMoving;
int currentState = 0;
void modeSelection(int num);
void airconTemperature(void);
void sing(void);
void sing1(void);
void light(void);
void smartDoorbell(void);
void burglaralarmsystem(void);
void washingmachine(void);
void FireAlarm(void);

// the setup function runs once when you press reset or power the board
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


void loop()
{
	modeSelection(num);
	{
		if (IR.decode()) //If a valid key code is detected
		{
			if (IR.isReleased())//If it is not the repeat code for long press
			{
				i = 0;
				buz.playTone(2500, 50);//every time you press the key, the buzzer will beep 2500Hz for 50ms
				switch (IR.keycode)
				{
				case KEY_ZERO: num = 0; break;
				case KEY_ONE: num = 1; break;
				case KEY_TWO: num = 2; break;
				case KEY_THREE: num = 3; break;
				case KEY_FOUR: num = 4; break;
				case KEY_FIVE: num = 5; break;
				case KEY_SIX: num = 6; break;
				case KEY_SEVEN: num = 7; break;
				case KEY_EIGHT: num = 8; break;
				case KEY_NINE: num = 9; break;
				case KEY_PLUS: num = num + 1; break;
				case KEY_MINUS: num = num - 1; break;
					delay(100);   //buzzer beep for 100ms
				}
				Serial.println(num);
				Serial.println(" is pressed"); //Show which button is pressed
				delay(100);   //buzzer beep for 100ms
			}
			IR.resume(); // Receive the next value


		}
		delay(100);
		//modeSelection(num);
	}
}


void modeSelection(int num) //Select which function to run
{
	switch (num)
	{
	case 0:
		light();
		break;
	case 1:
		airconTemperature();
		break;
	case 2:
		washingmachine();
		break;
	case 3:
		smartDoorbell();
		break;
	case 4:
		burglaralarmsystem();
		break;
	case 5:
		FireAlarm();
		break;
	case 6:
		break;
	case 7:
		break;
	case 8:
		break;
	case 9:
		break;
	default :
		break;
	}
}


void airconTemperature() //Display increase or decrease in temperature when button is pressed
{
	int8_t temp[4];
	if (temperature < 0) {
		temp[0] = INDEX_NEGATIVE_SIGN;
		temperature = abs(temperature);
	}
	else {
		if (temperature < 100) temp[0] = INDEX_BLANK;
		else temp[0] = temperature / 100;
	}
	temperature %= 100;
	temp[1] = temperature / 10;
	temp[2] = temperature % 10;
	temp[3] = 12; // 12 represents 'C' for displaying celsius degree symbol.
	disp.display(temp);
	//disp object calls TM1637 class member function to display numbers stored in temp array

	if (digitalRead(BUTTONK1) == 0) // check if button K1 is pressed (logic 0 when pressed)
	{
		delay(100); // add a small delay to debounce the button
		temperature++;
		temp[0] = temperature / 100;
		temp[1] = temperature / 10;
		temp[2] = temperature % 10;
		temp[3] = 12;
		//disp.display(temp);
		Serial.println("The temperature have been increased by one degree");//send the string to Serial monitor
		Serial.println(temp[0]);
		Serial.println(temp[1]);
		Serial.println(temp[2]);
		Serial.println(temp[3]);
		while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
	}
	else if (digitalRead(BUTTONK2) == 0) // check if button K2 is pressed (logic 0 when pressed)
	{
		delay(100); // add a small delay to debounce the button
		temperature--;
		temp[0] = temperature / 100;
		temp[1] = temperature / 10;
		temp[2] = temperature % 10;
		temp[3] = 12;
		//disp.display(temp);
		Serial.println("The temperature have been decreased by one degree");//send the string to Serial monitor
		Serial.println(temp[0]);
		Serial.println(temp[1]);
		Serial.println(temp[2]);
		Serial.println(temp[3]);
		while (digitalRead(BUTTONK2) == 0); //Ensure the button is released
	}
}


void light()
{
	float newresistaceoflight;
	float resistanceoflight = lightsensor.getRes();//if Rsensor is larger than 40 KOhm, the ambient light is very dark.
	//printf("%f\n", lightsensor);
	//if Rsensor is smaller than 10 KOhm, the ambient light is bright.
	newresistaceoflight = resistanceoflight * 100.0;
	Serial.println("The resistance of the Light sensor is ");
	Serial.print(resistanceoflight, 1);
	Serial.println(" KOhm");
	disp.display(newresistaceoflight);
	delay(1000);

	if (newresistaceoflight >= 400)
	{
		Serial.println("Enter the condition: Sing()\n ");
		digitalWrite(4, HIGH);//Red light will light up if light level is low
		sing();//buzzer will buzz when the light level is low
	}
	else
	{
		digitalWrite(4, LOW);//Red light will remain low if light value is high 
	}

}


void sing()
{
	functionIsRunning = 1; //Show that function has started running
	// iterate over the notes of the melody:
	int size = sizeof(jinglebell) / sizeof(int);
	Serial.println("Start to Sing the song\n");

	for (int thisNote = 0; thisNote < size; thisNote++)
	{
		//Serial.println("Start the for loop in  the song\n");
		//To force stop the code or let some function run inside sing() for convinience
		switch (num)
		{
		case 3:
			if (BUTTONK2 == 0)
			{
				functionIsRunning = 0;
			}
			break;
		case 5:
			knobValue = analogRead(KNOB_PIN); //read value of the knob and assign it to the variable
			if (knobValue >= 900)
			{
				Serial.println("Knobvalue > 900");
				digitalWrite(4, LOW);//Red light will remain low if light value is high 
				functionIsRunning = 0;
			}
			break;
		}

		if (functionIsRunning == 0)
			break;

		int noteDuration = 500 / tempo[thisNote];//a beat for 0.5 second

		buz.playTone(jinglebell[thisNote], noteDuration);

		// to distinguish the notes, set a minimum time between them.
		// the note's duration + 30% seems to work well:
		int pauseBetweenNotes = noteDuration * 0.30;
		delay(pauseBetweenNotes);
	}
	functionIsRunning = 0; //Shows the function stopped running
}


//sing1
void sing1()
{
	functionIsRunning = 1;
	// iterate over the notes of the melody:
	int size = sizeof(jinglebell) / sizeof(int);
	for (int thisNote = 0; thisNote < size; thisNote++)
	{
		int noteDuration = 500 / tempo[thisNote];//a beat for 0.5 second

		buz.playTone(jinglebell[thisNote], noteDuration);

		// to distinguish the notes, set a minimum time between them.
		// the note's duration + 30% seems to work well:
		int pauseBetweenNotes = noteDuration * 0.30;
		delay(pauseBetweenNotes);
	}
	functionIsRunning = 0;
}


//For Washing machine 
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
			disp.display(0);//Display 0
			break;
		case 1: //Filling
			//currentState++;
			// Simulate filling by turning on the filling LED
			buz.playTone(2500, 50);
			digitalWrite(4, HIGH);
			digitalWrite(5, LOW);
			digitalWrite(6, LOW);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is filling up with water");
			strcpy(washingmachineword, "Fill");
			disp.display(1);//Display 1
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}
			
			currentState = 2; //Agitating
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		case 2: //Agitating
			// Simulate agitation by turning on the agitating LED and motor
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, HIGH);
			digitalWrite(6, LOW);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is agitating");
			strcpy(washingmachineword, "AGT");
			disp.display(2);//Display 2
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}			
			currentState = 3; //Draining
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		case 3: //Draining
			// Simulate draining by turning on the draining LED and controlling a drain pump
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, LOW);
			digitalWrite(6, HIGH);
			digitalWrite(7, LOW);
			Serial.println("The washingmachine is Draining its water");
			strcpy(washingmachineword, "DRN");
			disp.display(3);//Display 3
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}			
			currentState = 4; //Spinning
			while (digitalRead(BUTTONK1) == 0); //Ensure the button is released
			break;
		case 4: //Spinning
			// Simulate spinning 
			buz.playTone(2500, 50);
			digitalWrite(4, LOW);
			digitalWrite(5, LOW);
			digitalWrite(6, LOW);
			digitalWrite(7, HIGH);
			Serial.println("The washingmachine is Spining it dry");
			strcpy(washingmachineword, "SPIN");
			disp.display(4);//Display 4
			for (i = 0; i < 4; i++)
			{
				Serial.println(washingmachineword[i]);
			}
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

//Doorbell
void smartDoorbell()
{
	int doorbell = digitalRead(BUTTONK1);
	if (doorbell == 0)
	{
		Serial.println("Doorbell ringing please respond zzz");
		Serial.println("Song singing");
		sing1();
		while (digitalRead(BUTTONK1) == 0);
		while (1) //Press the button
		{
			if (digitalRead(BUTTONK2) == 0)
			{
				break;
			}
			if (digitalRead(BUTTONK1) == 0) // check if button K1 is pressed (logic 0 when pressed)
			{
				delay(100); // add a small delay to debounce the button
				Serial.println("Button K1 is pressed");//send the string to Serial monitor
				panMoving = (panMoving + 1) % 2;
				while (digitalRead(BUTTONK1) == 0);
				/*Ensure the button is released (i.e. back to
				logic 1) before executing the next statement */
			}
			//Lower Servo (Channel 1) Control with Knob
			knobValue = analogRead(KNOB_PIN);
			degree = map(knobValue, 0, 1023, 90, -90);
			if (panMoving == 1)
			{
				degree = map(knobValue, 0, 1023, 90, -90);
				pwmController.setChannelPWM(1, pwmServo1.pwmForAngle(degree));
			}
			else
			{
				degree = map(knobValue, 0, 1023, 90, 0);
				pwmController.setChannelPWM(0, pwmServo1.pwmForAngle(degree));
			}
		}
	}
}

//Burglar alarm system
void burglaralarmsystem()
{
	if (digitalRead(BUTTONK2) == 0)
	{
		Serial.print("Alarm is activated");
		digitalWrite(5, LOW); // Turn off the green LED
		digitalWrite(4, HIGH);// Turn on red led
		sing1();
	}
	// If the button is not pressed, turn on the green LED
	digitalWrite(4, LOW);// Turn off red led
	digitalWrite(5, HIGH);//Turn on green LED
}

// Fire alarm system	
void FireAlarm()
{
	double newlux;
	double lux;
	double resistanceoflight2 = lightsensor.getRes();//if Rsensor is larger than 40 KOhm, the ambient light is very dark.
	lux = 325 * pow(resistanceoflight2, -1.4);
	newlux = lux / 10.0;
	disp.display(lux);//Illuminance

	Serial.print("Illuminance is almost "); // may be it is not exactly right
	Serial.print(lux, 1);
	Serial.println(" lux");
	delay(1000);

	knobValue = analogRead(KNOB_PIN); //read value of the knob and assign it to the variable
	Serial.println("Knob value: (range from 0 to 1023)");
	Serial.println(knobValue); //print out the value of the knob to the Serial monitor

	delay(100);

	analogWrite(4, knobValue / 4);
	if (newlux <= 10)
	{
		Serial.println("Lux < 10");
		knobValue == 0;//Check if the knob is =0
		digitalWrite(4, HIGH);//Red light will light up if light level is low
		sing();//buzzer will buzz when the light level is low
		delay(1000);
	}
}


