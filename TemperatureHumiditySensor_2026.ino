#include <string.h>
#include <stdlib.h>
#include <DHT.h>
#include <DHT_U.h>
#define Type DHT11
#include <LiquidCrystal.h>
LiquidCrystal lcd(7,8,9,10,11,12);
int greenLEDpin = 2;
int yellowLEDpin = 3;
int redLEDpin = 4;
int buttonPin = 5;
int buttonRead;
int temphumidpin = 6;
int buzzerpin = 13;
DHT HT(temphumidpin, Type);
float humidity;
float tempF;
float heatIndex;
int count = 1;
String outdoorConditions = "Waiting...";
int outdoorHigh = 0;
int outdoorLow = 0;
int rainChance = -1;
byte degSymbol[] = {
  B00100,
  B01010,
  B00100,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};
void receiveWeather() {

  if (Serial.available()) {

    String message = Serial.readStringUntil('\n');

    char buffer[100];
    message.toCharArray(buffer, sizeof(buffer));

    char* token = strtok(buffer, ",");

    if (token != NULL && strcmp(token, "WX") == 0) {

      token = strtok(NULL, ",");
      if (token != NULL)
        outdoorConditions = token;

      token = strtok(NULL, ",");
      if (token != NULL)
        outdoorHigh = atoi(token);

      token = strtok(NULL, ",");
      if (token != NULL)
        outdoorLow = atoi(token);

      token = strtok(NULL, ",");
      if (token != NULL)
        rainChance = atoi(token);
    }
  }
}
void setup() {
  // put your setup code here, to run once:
pinMode(greenLEDpin, OUTPUT);
pinMode(yellowLEDpin, OUTPUT);
pinMode(redLEDpin, OUTPUT);
pinMode(buttonPin, INPUT);
pinMode(temphumidpin, INPUT);
pinMode(buzzerpin, OUTPUT);
Serial.begin(9600);
lcd.begin(16,2);
lcd.createChar(0,degSymbol);
HT.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
humidity = HT.readHumidity();
tempF = HT.readTemperature(true);
heatIndex = 1.1*tempF + 0.047*humidity - 10.3;

receiveWeather();

buttonRead=digitalRead(buttonPin);
if (buttonRead==1) {
  count+=1;
  delay(750);
}

if (count%6 == 1) {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temp: ");
  lcd.print(tempF);
  lcd.write(byte(0));
  lcd.print("F");
  delay(100);
}

if (count%6 == 2) {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Humidity: ");
  lcd.print(humidity);
  lcd.print("%");
  delay(100);
}

if (count%6 == 3){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("HI: ");
  lcd.print(heatIndex);
  lcd.write(byte(0));
  lcd.print("F");
  delay(100);
}

if (count%6 == 4){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Condition: ");
  lcd.setCursor(0,1);
  lcd.print(outdoorConditions);
  delay(100);
}

if (count%6 == 5){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("High: ");
  lcd.print(outdoorHigh);
  lcd.write(byte(0));
  lcd.print("F");
  lcd.setCursor(0,1);
  lcd.print("Low: ");
  lcd.print(outdoorLow);
  lcd.write(byte(0));
  lcd.print("F");
  delay(100);
}

if (count%6 == 0){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Rain: ");
  if (rainChance == -1) {
    lcd.print("Waiting...");
  }
  else {
    lcd.print(rainChance);
    lcd.print("%");
  }
  delay(100);
}

if (heatIndex<=80) {
  digitalWrite(greenLEDpin, HIGH);
  digitalWrite(yellowLEDpin, LOW);
  digitalWrite(redLEDpin, LOW);
  digitalWrite(buzzerpin, LOW);
}

if (heatIndex>80 && heatIndex<90) {
  digitalWrite(greenLEDpin, LOW);
  digitalWrite(yellowLEDpin, HIGH);
  digitalWrite(redLEDpin, LOW);
  digitalWrite(buzzerpin, LOW);
}

if(heatIndex>=90) {
  digitalWrite(greenLEDpin, LOW);
  digitalWrite(yellowLEDpin, LOW);
  digitalWrite(redLEDpin, HIGH);
  digitalWrite(buzzerpin, HIGH);
}


}
