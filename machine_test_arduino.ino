#include <Wire.h>
//#include <Adafruit_Sensor.h>
//#include <Adafruit_BME280.h>

#define temp_pin 34
#define buzzer_pin 2
#define LED_yellow 23 
#define LED_red 19
#define LED_blue 18
#define LED_green 5
#define button1 35

//Adafruit_BME280 temp_sense
int sys_active_flag = 0;
int alarm_active_flag = 0;
int milli_flag = 0;
int temperature = 0;
int temp_threshold = 35;
int alarm_count = 0;
int active_count = 0;
unsigned long int prev_delay = 0;
const int BETA = 3095;
void setup() {
  pinMode(temp_pin,INPUT);
  pinMode(buzzer_pin,OUTPUT);
  pinMode(LED_yellow,OUTPUT);
  pinMode(LED_red,OUTPUT);
  pinMode(LED_blue,OUTPUT);
  pinMode(LED_green,OUTPUT);
  pinMode(button1,INPUT);
  digitalWrite(LED_yellow,HIGH);
  Serial.begin(115200);
  //Wire.begin(21,22);
}

void loop() {
  if(digitalRead(button1) == HIGH)
  {

   // delay(400);
   if(!milli_flag)
    {
      milli_flag = 1;
      prev_delay = millis();
    }
    if((millis()- prev_delay) >= 400)
    {
      if(digitalRead(button1) == HIGH)
      {
        sys_active_flag = 1;
        digitalWrite(LED_yellow,LOW);
        digitalWrite(LED_blue,HIGH);
        prev_delay = millis();
      }
    }
  }

  while(sys_active_flag)
  {
    if((millis()-prev_delay)>=1000)
    {
      prev_delay = millis();
      temperature = analogRead(temp_pin);
       temperature = 1 / (log(1 / (1023. / temperature - 1)) / BETA + 1.0 / 298.15) - 273.15;
      if(temperature > temp_threshold)
      {
        alarm_count++;
      }
      else
      {
        alarm_count = 0;
      }
      if(alarm_count >=3)
      {
        digitalWrite(buzzer_pin,HIGH);
        digitalWrite(LED_blue,LOW);
        digitalWrite(LED_red,HIGH);
        alarm_active_flag = 1;
        prev_delay = millis();
        alarm_count = 0;
      }

    }
    while(alarm_active_flag)
    {
      if(((millis()-prev_delay) % 200)==0)
      {
        if(digitalRead(button1) == HIGH)
        {
          alarm_count++;
        }
      }
      if(((millis()- prev_delay)<=1500) && (alarm_count>=3))
      {
        digitalWrite(LED_green,HIGH);
        delay(2000);
        digitalWrite(LED_blue,HIGH);
        alarm_active_flag = 0;
      }
    }
    
    if(digitalRead(button1) == HIGH)
    {
      if(((millis()-prev_delay)%1)==0)
      {
          active_count++;
      }
      if(active_count > 2000)
      {
        sys_active_flag = 0;
        digitalWrite(LED_blue,LOW);
        digitalWrite(LED_yellow,HIGH);
      }
    }
    else
    {
      active_count = 0;
    }
  }

}


