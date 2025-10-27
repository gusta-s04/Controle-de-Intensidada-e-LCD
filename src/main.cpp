#include <Arduino.h>
#include <Bounce2.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

/*Bounce btn = Bounce();


bool estadoAnteriorBotao = 1;
bool estadoBotao = 1;
bool estadoLed = 1;
int contar = 1;

void setup()
{
  Serial.begin(9600);
  pinMode(26, OUTPUT);
  btn.attach(27, INPUT_PULLUP);
}

void loop(){
  btn.update(); 

  estadoBotao = digitalRead(27);
  if (estadoAnteriorBotao == 1 && estadoBotao == 0)
  {

    estadoLed = !estadoLed;
    Serial.println (contar++);


  }

    digitalWrite(26, estadoLed);
 

  estadoAnteriorBotao = estadoBotao;

  delay(50);
}
*/

LiquidCrystal_I2C lcd(0x27,20,4);

Bounce btn = Bounce();
Bounce btn2 = Bounce();

bool estadolcd = 0;
int contar = 0;

void setup()
{
  Serial.begin(9600);
  pinMode(26, OUTPUT);
  btn.attach(27, INPUT_PULLUP);
  btn2.attach(33, INPUT_PULLUP);
  lcd.init(); 
  lcd.backlight();

}


void loop(){
  btn.update(); 
  btn2.update(); 

  if(btn.fell() && contar < 100) {
contar += 20;
  }

  if(btn2.fell() && contar >0){
    contar -=20;
  }
  int valorRemap = map(contar, 0, 100, 0, 255);
  analogWrite(26, valorRemap);

  lcd.setCursor(0,0);
  lcd.print("Contador: ");
  lcd.print (contar);
  lcd.print("% ");
}