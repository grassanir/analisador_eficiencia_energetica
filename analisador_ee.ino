/****************************************
 * Define Constants
 ****************************************/

#include "UbidotsEsp32Mqtt.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "EmonLib.h"                   // Include Emon Library


EnergyMonitor emon1, emon2, emon3;  


//const char *UBIDOTS_TOKEN = "BBUS-xGipm5yPzIkIYkpY5mxaAYN8gBJndN";  // Put here your Ubidots TOKEN
const char *UBIDOTS_TOKEN = "BBUS-9hPvpfvckHAXOip9UEvqAxydBAkafF";  // Put here your Ubidots TOKEN
const char *WIFI_SSID = "ANALISADOR EE";      // Put here your Wi-Fi SSID
const char *WIFI_PASS = "eficiencia";
const char* hostname = "esp32-analisador-ee";      // Put here your Wi-Fi password
const char *DEVICE_LABEL = "home_automation";   // Put here your Device label to which data  will be published
const char *VARIABLE_LABEL = "value"; // Counter value
const char *VARIABLE_LABEL2 = "relay1"; // to control the relay
const char *VARIABLE_LABEL3 = "accx"; // to control the relay
const char *VARIABLE_LABEL4 = "accy"; // to control the relay
const char *VARIABLE_LABEL5 = "accz"; // to control the relay
const char *VARIABLE_LABEL6 = "temperature"; // to control the relay
const char *VARIABLE_LABEL7 = "current1"; // to control the relay
const char *VARIABLE_LABEL8 = "current2"; // to control the relay
const char *VARIABLE_LABEL9 = "current3"; // to control the relay

 
const int PUBLISH_FREQUENCY = 1000; // Update rate in milliseconds
 
unsigned long timer;
uint8_t analogPin = 36; // Pin used to read data from GPIO34 ADC_CH6.
 
float value=0; // To store incoming value.
int Relay1 = 13;
float current1, current2, current3;
 
 
int counter = 0;
//int accx = 0;
//int accy = 0;
//int accz = 0;

//adafruit part

Adafruit_MPU6050 mpu;

sensors_event_t a, g, temp;
float accx, accy, accz, previousaccx, previousaccy, previousaccz;
float temperature;

// Init MPU6050
void initMPU(){
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");
  delay(3000);
}

//ubidots part
 
Ubidots ubidots(UBIDOTS_TOKEN);
 
/****************************************
 * Auxiliar Functions
 ****************************************/
 
// cast from an array of chars to float value.
float btof(byte * payload, unsigned int length) {
  char * demo = (char *) malloc(sizeof(char) * 10);
  for (int i = 0; i < length; i++) {
    demo[i] = payload[i];
  }
  float value = atof(demo);
  free(demo);
  return value;
}
 
 
// Callback to handle subscription
 
void callback(char* topic, byte* payload, unsigned int length) {
  value = btof(payload, length);
  Serial.println(value);
 
if (value == 0.00)
{
  Serial.println("Light1 turned off"); 
  digitalWrite(Relay1, LOW); 
  
}
 
if (value == 1.00)
{
  Serial.println("Light1 turned ON"); 
  digitalWrite(Relay1, HIGH); 
    
}
   
}
 
/****************************************
 * Main Functions
 ****************************************/
 
void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  emon1.current(34, 16);             // Current: input pin, calibration.
  emon2.current(35, 16);             // Current: input pin, calibration.
  emon3.current(32, 16);             // Current: input pin, calibration.
  ubidots.setDebug(true);  // uncomment this to make debug messages available
  ubidots.connectToWifi(WIFI_SSID, WIFI_PASS, hostname);
  ubidots.setCallback(callback);
  ubidots.setup();
  ubidots.reconnect();
  initMPU();

  mpu.getEvent(&a, &g, &temp);
  // Get current acceleration values
  previousaccx = a.acceleration.x; 
  previousaccy = a.acceleration.y; 
  previousaccz = a.acceleration.z;   
  timer = millis();
 
  ubidots.subscribeLastValue(DEVICE_LABEL, VARIABLE_LABEL2); // Insert the dataSource and Variable's Labels
  
pinMode(Relay1, OUTPUT); 
}
 
void loop()
{

  mpu.getEvent(&a, &g, &temp);
  // Get current acceleration values
  /*if (previousaccx>0){
    accx = a.acceleration.x - previousaccx;
  }
  else{
    accx = a.acceleration.x + previousaccx;
  }

  if (previousaccy>0){
    accy = a.acceleration.x - previousaccy;
  }

  else{
    accy = a.acceleration.x + previousaccy;
  }
  if (previousaccx>0){
    accz = a.acceleration.x - previousaccz;
  }
  else{
    accz = a.acceleration.x + previousaccz;
  }
  */
  accx = a.acceleration.x - previousaccx;
  accy = a.acceleration.y - previousaccy;
  accz = a.acceleration.z - previousaccz;
  temperature = temp.temperature;
  current1 = emon1.calcIrms(1480);  // Calculate Irms only
  current2 = emon2.calcIrms(1480);  // Calculate Irms only
  current3 = emon3.calcIrms(1480);  // Calculate Irms only
  //Serial.println(current1);
  //Serial.println(current2);
  //Serial.println(current3);
  // put your main code here, to run repeatedly:
  if (!ubidots.connected())
  {
    ubidots.reconnect();
    ubidots.subscribeLastValue(DEVICE_LABEL, VARIABLE_LABEL2); // Insert the dataSource and Variable's Labels
  }
  if ((millis() - timer) > PUBLISH_FREQUENCY) // triggers the routine every 5 seconds
  {
    //float value = analogRead(analogPin);
    float value = map(analogRead(analogPin), 2400, 3650, 0, 100);
    ubidots.add(VARIABLE_LABEL, value); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL3, accx); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL4, accy); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL5, accz); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL6, temperature); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL7, current1); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL8, current2); // Insert your variable Labels and the value to be sent
    ubidots.add(VARIABLE_LABEL9, current3); // Insert your variable Labels and the value to be sent
    ubidots.publish(DEVICE_LABEL);
    timer = millis();
    
    //counter++;
    //accx = counter + 5;
    //accy = counter + 10;
    //accz = counter + 15;
    //if (counter == 40)
    //{
    //  counter = 0;
    //}
 
  }
  ubidots.loop();
}