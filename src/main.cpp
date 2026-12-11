#include <Arduino.h>
#include "rgb_lcd.h"
#include "ESP32Encoder.h"

const int potPin = 33;
const int pwmPin = 27;
const int SensPin = 26;
const int Bp2Pin = 0;
const int Bp1Pin = 2;
const int Bp0Pin = 12;
const int EncoderPinA = 23;
const int EncoderPinB = 19;
const int CNYpin = 36;

void raz_balayeur();
void aller(int position);

rgb_lcd lcd;

int pot = 0;
int rapCyc = 0;
int sens = 0;
int Etat =0;
int Bp2 = 0;
int Bp1 = 0;
int Bp0 = 0;
ESP32Encoder encoder;
long Position = 0;

void setup() {
  
  // Active les résistances de tirage internes (pull-up)
  ESP32Encoder::useInternalWeakPullResistors = puType::up;

  // Initialise la liaison avec le terminal
  encoder.attachFullQuad ( EncoderPinA, EncoderPinB );
  encoder.setCount ( 0 );
  Serial.begin(115200);
  pinMode(SensPin, OUTPUT); // Configure la broche SensPin en sortie
  pinMode(Bp2Pin, INPUT_PULLUP); // Configure la broche Bp2Pin en entrée avec résistance de tirage interne
  pinMode(Bp1Pin, INPUT_PULLUP); // Configure la broche Bp1Pin en entrée avec résistance de tirage interne
  pinMode(Bp0Pin, INPUT_PULLUP); // Configure la broche Bp0Pin en entrée avec résistance de tirage interne

  // Initialise l'écran LCD
  Wire1.setPins(15, 5);
  lcd.begin(16, 2, LCD_5x8DOTS, Wire1);
  lcd.setCursor(0, 0);
  lcd.printf("Trieur de balles");
  ledcAttach(pwmPin, 25000, 11); // Configure le PWM à 1 kHz
  ledcWrite(pwmPin, 2048/4); // Initialise le PWM à 25%
}

void loop() {

    Position = encoder.getCount()/2; // Lit la valeur de l'encodeur et divise par 2 pour obtenir la position réelle
    int capt_cny=analogRead(CNYpin);
    if (capt_cny==4095){
        encoder.setCount(0);
    }

    pot = analogRead(potPin); // Lit la valeur du potentiomètre
    rapCyc = pot/4; // Calcule le rapport cyclique en fonction de la valeur du potentiomètre


    Bp2 = digitalRead(Bp2Pin); // Lit l'état du bouton Bp2
    Bp1 = digitalRead(Bp1Pin); // Lit l'état du bouton Bp1
    Bp0 = digitalRead(Bp0Pin); // Lit l'état du bouton Bp0
    if (Bp2 == 0) { // Si le bouton Bp2 est appuyé
        sens = !sens; // Inverse le sens de rotation
        delay(500); // Attends 500 ms pour éviter les rebonds du bouton
    }
    if (sens == 0) { // Si le sens est 0
        digitalWrite(SensPin, 0); // Met la broche SensPin à 0
    } else { // Sinon
        digitalWrite(SensPin, 1); // Met la broche SensPin à 1
    }
    ledcWrite(pwmPin, rapCyc); // Initialise le PWM à rzapCyc
    

    lcd.setCursor(0, 1); // Positionne le curseur sur la deuxième ligne de l'écran LCD
    lcd.printf("%1d %1d %1d vit : %4d", Bp2, Bp1, Bp0, pot);// Affiche la valeur du potentiomètre sur l'écran LCD
    Serial.printf("etat :  %d \n", Etat);
    Serial.printf("compteur :  %d \n", Position);

switch (Etat)
{
    case 0: 
    raz_balayeur();
    delay(100);
    Etat=4;
    break;

    case 1 :
        aller(3);
        delay(100);
        Etat=0;
        break;

    case 2 :
        aller(4);
        delay(100);
        Etat=0;
        break;

    case 3 : 
        for(int i=1; i<=7; i++){
            aller(i);
            delay(200);
        }
        delay (100);

        sens = !sens;
        digitalWrite(SensPin, sens);
        for(int i=1; i<=7; i++){
            aller(i);
            delay(200);
        }
        Etat=0;
        break;

    case 4:
        Bp2 = digitalRead(Bp2Pin); // Lit l'état du bouton Bp2
        Bp1 = digitalRead(Bp1Pin); // Lit l'état du bouton Bp1
        Bp0 = digitalRead(Bp0Pin); // Lit l'état du bouton Bp0
        if(Bp2==0){
            Etat=1;
        }
        else if(Bp1==0){
            Etat=2;
        }
        else if(Bp0==0){
            Etat = 3;
        }
        break;

    default:
        break;
    }
}


void raz_balayeur(){
    Serial.printf("raz \n");
    int capt_cny=analogRead(CNYpin);
    int capt_moteur=encoder.getCount()/2;
    int vitesseraz=35;
    if (capt_moteur>210){
        digitalWrite(SensPin, 0);
    }
    else if (capt_moteur<0){
        digitalWrite(SensPin, 1);
    }
    while (capt_cny!=4095){
        ledcWrite(pwmPin, vitesseraz*2048/100);
        capt_cny=analogRead(CNYpin);
    }
    ledcWrite(pwmPin, 0);
    Serial.printf("raz ok \n");

    return;
}
void aller(int position){
    Serial.printf("aller à : %d \n", position);
    int capt_moteur=encoder.getCount()/2;
    int vitessevoyage=35;
    int PosAtteindre=position*52;
    if (capt_moteur<(PosAtteindre-210)){
        digitalWrite(SensPin, 0);
    }
    else if (capt_moteur>(PosAtteindre-210)){
        digitalWrite(SensPin, 1);
    }
    while (capt_moteur>PosAtteindre+10 || capt_moteur<PosAtteindre-10){
        ledcWrite(pwmPin, vitessevoyage*2048/100);
        capt_moteur=encoder.getCount()/2;
    }
    ledcWrite(pwmPin, 0);
    Serial.printf("aller ok \n");

    return;
}