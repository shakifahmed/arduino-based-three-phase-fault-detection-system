
//-------------------------------------------------\\
//*******************   EEPROM   *******************\\
//-------------------------------------------------\\

#include <EEPROM.h>   // include the library for EEPROM:
int addr = 0;   // the current address in the EEPROM
int Reset_state;  // Variable for Reset State
int Reset_Pin = 2; //Declare the Reset Pin


//-------------------------------------------------\\
//**************   VOLTAGE SENSOR 1   **************\\
//-------------------------------------------------\\

int VS1_Pin = A0;        // Voltage Sensor 1 is connected to the A0 Pin of Arduino
//  Declare The Variales
double sensorValueA1 = 0;
double sensorValueA2 = 0;
int crosscountA = 0;
int climb_flagA = 0;
int valA[100];
int maxA_v = 0;
double VmaxDA = 0;
double VeffDA = 0;
double VeffA = 0;
int VolA;


//-------------------------------------------------\\
//**************   VOLTAGE SENSOR 2   **************\\
//-------------------------------------------------\\

int VS2_Pin = A1;   // Voltage Sensor 2 is connected to the A1 Pin of Arduino
double sensorValueB1 = 0;
double sensorValueB2 = 0;
int crosscountB = 0;
int climb_flagB = 0;
int valB[100];
int maxB_v = 0;
double VmaxDB = 0;
double VeffDB = 0;
double VeffB = 0;
int VolB;


//-------------------------------------------------\\
//**************   VOLTAGE SENSOR 3   **************\\
//-------------------------------------------------\\

int VS3_Pin = A2;   // Voltage Sensor 3 is connected to the A2 Pin of Arduino
double sensorValueC1 = 0;
double sensorValueC2 = 0;
int crosscountC = 0;
int climb_flagC = 0;
int valC[100];
int maxC_v = 0;
double VmaxDC = 0;
double VeffDC = 0;
double VeffC = 0;
int VolC;


//-------------------------------------------------\\
//********************   RELAYS   ********************\\
//-------------------------------------------------\\

// Initilize the pin numbers
int relay1_pin = 6; //Relay 1 is connected to Arduino pin 1
int relay2_pin = 5;
int relay3_pin = 4;
int relay4_pin = 3;


//-------------------------------------------------\\
//********************   LCD   ********************\\
//-------------------------------------------------\\

#include <LiquidCrystal.h> // include the library for LCD:

// LiquidCrystal lcd(RS, E, D4,D5, D6, D7);// initialize the library with the numbers of the interface pins
   LiquidCrystal lcd(12, 11,10, 9, 8,  7); // initialize the library with the numbers of the interface pins

void setup() 
{
  Serial.begin(9600);   // Enable the Serial Communication with Baudrate 9600
  
  //-------------------------------------------------\\
  //********************   LCD   ********************\\
  //-------------------------------------------------\\

  lcd.begin(20,4);      // set up the LCD's number of columns and rows:
  lcd.setCursor(0,0);     // set the cursor to column 0, Row 0
  lcd.print("     Welcome To");   // print the message here:
  lcd.setCursor(0, 1);      // set the cursor to column 0, Row 1
  lcd.print(" Three Phase Fault");   // print the message here:
  lcd.setCursor(0, 2);      // set the cursor to column 0, Row 2
  lcd.print("  Detection System");   // print the message here:
  lcd.setCursor(0, 3);      // set the cursor to column 0, Row 3
  lcd.print("  Haris and Khalid");   // print the message here:
  delay(2000);   //Delay in Milli Seconds
  lcd.clear();

//-------------------------------------------------\\
//********************   RELAYS   ********************\\
//-------------------------------------------------\\

// initialize digital pin  as an output.
  pinMode(relay1_pin,OUTPUT);
  pinMode(relay2_pin, OUTPUT);
  pinMode(relay3_pin, OUTPUT);
  pinMode(relay4_pin, OUTPUT);

// Initially set the Relays at the normal State
  digitalWrite(relay1_pin, HIGH); 
  digitalWrite(relay2_pin, HIGH); 
  digitalWrite(relay3_pin, HIGH); 
  digitalWrite(relay4_pin, HIGH); 


//-------------------------------------------------\\
//*******************   EEPROM   *******************\\
//-------------------------------------------------\\

  pinMode(Reset_Pin,INPUT_PULLUP);  //Set the Pin Mode

}

void loop() 
{
  Reset_state  = EEPROM.read(addr);
  Serial.println(Reset_state);
  if (addr == 0)
  {
    lcd.setCursor(0,3);
    lcd.print("No Fault");
    
    Voltage1();   //Call the Function - For Voltage Sensor 1
    Voltage2();   //Call the Function - For Voltage Sensor 2
    Voltage3();   //Call the Function - For Voltage Sensor 3


//Check if There is Fault at Phase Red
  if(VolA<150 || VolA>300)
  {
    // Turn off the Power Supply (Relays OFF)
    digitalWrite(relay1_pin, LOW); 
    digitalWrite(relay2_pin, LOW); 
    digitalWrite(relay3_pin, LOW); 
    digitalWrite(relay4_pin, LOW);
    delay(2000);
    
    Voltage1();
    if(VolA<150 || VolA>300)
    {
      digitalWrite(relay1_pin, LOW); 
      digitalWrite(relay2_pin, LOW); 
      digitalWrite(relay3_pin, LOW); 
      digitalWrite(relay4_pin, LOW);
    }
    else
    {
      digitalWrite(relay1_pin, HIGH); 
      digitalWrite(relay2_pin, HIGH); 
      digitalWrite(relay3_pin, HIGH); 
      digitalWrite(relay4_pin, HIGH); 
    }
  }
  
//Check if There is Fault at Phase Yellow
  else if(VolB<150 || VolB>300)
  {
    // Turn off the Power Supply (Relays OFF)
    digitalWrite(relay1_pin, LOW); 
    digitalWrite(relay2_pin, LOW); 
    digitalWrite(relay3_pin, LOW); 
    digitalWrite(relay4_pin, LOW); 
    delay(2000);
        
    Voltage2();
    if(VolB<150 || VolB>300)
    {
      digitalWrite(relay1_pin, LOW); 
      digitalWrite(relay2_pin, LOW); 
      digitalWrite(relay3_pin, LOW); 
      digitalWrite(relay4_pin, LOW);
    }
    else
    {
      digitalWrite(relay1_pin, HIGH); 
      digitalWrite(relay2_pin, HIGH); 
      digitalWrite(relay3_pin, HIGH); 
      digitalWrite(relay4_pin, HIGH); 
    }
  }

//Check if There is Fault at Phase Blue
  else if(VolC<150 || VolC>300)
  {
    // Turn off the Power Supply (Relays OFF)
    digitalWrite(relay1_pin, LOW); 
    digitalWrite(relay2_pin, LOW); 
    digitalWrite(relay3_pin, LOW); 
    digitalWrite(relay4_pin, LOW); 
    delay(2000);
        
    Voltage3();
    if(VolC<150 || VolC>300)
    {
      digitalWrite(relay1_pin, LOW); 
      digitalWrite(relay2_pin, LOW); 
      digitalWrite(relay3_pin, LOW); 
      digitalWrite(relay4_pin, LOW);
    }
    else
    {
      digitalWrite(relay1_pin, HIGH); 
      digitalWrite(relay2_pin, HIGH); 
      digitalWrite(relay3_pin, HIGH); 
      digitalWrite(relay4_pin, HIGH); 
    }
  }
  }
  else if (addr == 1)
  {
    lcd.setCursor(0,0);
    lcd.print("  Permanant Fault       ");
    lcd.setCursor(0,1);
    lcd.print("  Please Press The       ");
    lcd.setCursor(0,2);
    lcd.print("    Reset Button       ");
  }

}


//-------------------------------------------------\\
//**************   VOLTAGE SENSOR 1   **************\\
//-------------------------------------------------\\

void Voltage1()
{
    for ( int i = 0; i < 100; i++ ) {
    sensorValueA1 = analogRead(VS1_Pin);
    if (analogRead(VS1_Pin) > 511) {
      valA[i] = sensorValueA1;
    }
    else {
      valA[i] = 0;
    }
    delay(1);
  }

  maxA_v = 0;

  for ( int i = 0; i < 100; i++ )
  {
    if ( valA[i] > maxA_v )
    {
      maxA_v = valA[i];
    }
    valA[i] = 0;
  }
  if (maxA_v != 0) {


    VmaxDA = maxA_v;
    VeffDA = VmaxDA / sqrt(2);
    VeffA = (((VeffDA - 431.1) / -90.24) * -210.2) + 210.2;
  }
  else {
    VeffA = 0;
  }
  VolA = VeffA;
  
  if(VolA>199 && VolA<251)
  {
    VolA =220;
  }
  else if(VolA<100)
  {
    VolA =0;
  }
  else
  {
    VolA = VeffA;
  }
  
  Serial.print("Voltage R: ");
  Serial.print(VolA);
  lcd.setCursor(0,0);
  lcd.print("Voltage R: ");
  lcd.print(VolA);
  lcd.print("v     ");
  VmaxDA = 0;

//  delay(100);
  return VolA;
}


//-------------------------------------------------\\
//**************   VOLTAGE SENSOR 2   **************\\
//-------------------------------------------------\\

void Voltage2()
{
    for ( int i = 0; i < 100; i++ ) {
    sensorValueB1 = analogRead(VS2_Pin);
    if (analogRead(VS2_Pin) > 511) {
      valB[i] = sensorValueB1;
    }
    else {
      valB[i] = 0;
    }
    delay(1);
  }

  maxB_v = 0;

  for ( int i = 0; i < 100; i++ )
  {
    if ( valB[i] > maxB_v )
    {
      maxB_v = valB[i];
    }
    valB[i] = 0;
  }
  if (maxB_v != 0) {


    VmaxDB = maxB_v;
    VeffDB = VmaxDB / sqrt(2);
    VeffB = (((VeffDB - 424.76) / -90.24) * -210.2) + 210.2;
  }
  else {
    VeffB = 0;
  }
  VolB = VeffB;
  
  if(VolB>199 && VolB<251)
  {
    VolB =220;
  }
  else if(VolB<100)
  {
    VolB =0;
  }
  else
  {
    VolB = VeffB;
  }
  
  Serial.print("       Voltage Y: ");
  Serial.print(VolB);
  lcd.setCursor(0,1);
  lcd.print("Voltage Y: ");
  lcd.print(VolB);
  lcd.print("v     ");
  VmaxDB = 0;

//  delay(100);
  return VolB;
}


//-------------------------------------------------\\
//**************   VOLTAGE SENSOR 3   **************\\
//-------------------------------------------------\\

void Voltage3()
{
  for ( int i = 0; i < 100; i++ ) {
    sensorValueC1 = analogRead(VS3_Pin);
    if (analogRead(VS3_Pin) > 511) {
      valC[i] = sensorValueC1;
    }
    else {
      valC[i] = 0;
    }
    delay(1);
  }

  maxC_v = 0;

  for ( int i = 0; i < 100; i++ )
  {
    if ( valC[i] > maxC_v )
    {
      maxC_v = valC[i];
    }
    valC[i] = 0;
  }
  if (maxC_v != 0) {


    VmaxDC = maxC_v;
    VeffDC = VmaxDC / sqrt(2);
    VeffC = (((VeffDC - 424.76) / -90.24) * -210.2) + 210.2;
  }
  else {
    VeffC = 0;
  }
  VolC = VeffC;
  
  if(VolC>199 && VolC<251)
  {
    VolC =220;
  }
  else if(VolC<100)
  {
    VolC =0;
  }
  else
  {
    VolC = VeffC;
  }
  
  Serial.print("     Voltage  B: ");
  Serial.println(VolC);
  lcd.setCursor(0,2);
  lcd.print("Voltage B: ");
  lcd.print(VolC);
  lcd.print("v     ");
  VmaxDC = 0;

//  delay(100);
  return VolC;
}

