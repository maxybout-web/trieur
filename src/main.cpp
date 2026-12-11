#include <Arduino.h>
#include "rgb_lcd.h"
#include "ESP32Encoder.h"

const int potPin = 33;
const int pwmPin = 27;
const int SensPin = 26;
const int Bp2Pin = 0;
const int EncoderPinA = 23;
const int EncoderPinB = 19;


rgb_lcd lcd;

int pot = 0;
int rapCyc = 0;
int sens = 0;
int Bp2 = 0;

ESP32Encoder encoder;
long newPosition = 0;

void setup() {
  
  // Active les résistances de tirage internes (pull-up)
  ESP32Encoder::useInternalWeakPullResistors = puType::up;

  // Initialise la liaison avec le terminal
  encoder.attachFullQuad ( EncoderPinA, EncoderPinB );
  encoder.setCount ( 0 );
  Serial.begin(115200);
  pinMode(SensPin, OUTPUT); // Configure la broche SensPin en sortie
  // Initialise l'écran LCD
  Wire1.setPins(15, 5);
  lcd.begin(16, 2, LCD_5x8DOTS, Wire1);
  lcd.setCursor(0, 0);
  lcd.printf("Trieur de balles");
  ledcAttach(pwmPin, 25000, 11); // Configure le PWM à 1 kHz
  ledcWrite(pwmPin, 2048/4); // Initialise le PWM à 25%
}

void loop() {

    newPosition = encoder.getCount()/2; // Lit la valeur de l'encodeur et divise par 2 pour obtenir la position réelle
    Serial.printf("encoder :  %d \n", newPosition); // Affiche la valeur de l'encodeur sur le terminal
    rapCyc = pot/4; // Calcule le rapport cyclique en fonction de la valeur du potentiomètre
    Bp2 = digitalRead(Bp2Pin); // Lit l'état du bouton Bp2
    if (Bp2 == 0) { // Si le bouton Bp2 est appuyé
        sens = !sens; // Inverse le sens de rotation
        delay(500); // Attends 500 ms pour éviter les rebonds du bouton
    }
    if (sens == 0) { // Si le sens est 0
        digitalWrite(SensPin, 0); // Met la broche SensPin à 0
    } else { // Sinon
        digitalWrite(SensPin, 1); // Met la broche SensPin à 1
    }

    ledcWrite(pwmPin, rapCyc); // Initialise le PWM à 25%
    pot = analogRead(potPin); // Lit la valeur du potentiomètre
    lcd.setCursor(0, 1); // Positionne le curseur sur la deuxième ligne de l'écran LCD
    lcd.printf("pot : %4d", pot);// Affiche la valeur du potentiomètre sur l'écran LCD
}
