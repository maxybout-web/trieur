#include <Arduino.h>
#include "rgb_lcd.h"
#include "ESP32Encoder.h"

const int potPin = 33;
const int pwmPin = 27;
const int SensPin = 26;
const int ONOFFPin = 25;
const int Bp2Pin = 0;
const int Bp1Pin = 2;
const int Bp0Pin = 12;
const int EncoderPinA = 23;
const int EncoderPinB = 19;
const int CNYpin = 36;
const int OUTpin = 32;

void vTaskPeriodique(void *pvParameters);
void raz_balayeur();
void aller(int position);
void moteurONOFF(bool etat, bool sens, int vitesse);
int zmdem();

rgb_lcd lcd;

int pot = 0;
int rapCyc = 0;
bool mot_sens = true;
int mot_on = 0;
int Etat = 0;
int Bp2 = 0;
int Bp1 = 0;
int Bp0 = 0;
ESP32Encoder encoder;
long Position = 0;
bool out = 0;
int compteur = 0, compteur2 = 0;
float vitesse_filtre = 0.0;
void setup()
{
    Serial.begin(115200);

    // Active les résistances de tirage internes (pull-up)
    ESP32Encoder::useInternalWeakPullResistors = puType::up;

    // Initialise la liaison avec le terminal série
    pinMode(SensPin, OUTPUT);      // Configure la broche SensPin en sortie
    pinMode(ONOFFPin, OUTPUT);     // Configure la broche ONOFFPin en sortie
    pinMode(Bp2Pin, INPUT_PULLUP); // Configure la broche Bp2Pin en entrée avec résistance de tirage interne
    pinMode(Bp1Pin, INPUT_PULLUP); // Configure la broche Bp1Pin en entrée avec résistance de tirage interne
    pinMode(Bp0Pin, INPUT_PULLUP); // Configure la broche Bp0Pin en entrée avec résistance de tirage interne
    pinMode(OUTpin, OUTPUT);       // Configure la broche out en sortie

    // Initialise l'écran LCD
    Wire1.setPins(15, 5);
    lcd.begin(16, 2, LCD_5x8DOTS, Wire1);
    lcd.setCursor(0, 0);
    lcd.printf("Trieur de balles");
    // config PWM
    ledcAttach(pwmPin, 25000, 11); // Configure le PWM à 1 kHz
    digitalWrite(ONOFFPin, 0);     // Met la broche ONOFFPin à 0 pour désactiver le moteur

    // Creation de la tache : 8192 octets de pile, priorite 2
    xTaskCreate(vTaskPeriodique, "Vitesse", 8192, NULL, 2, NULL);

    digitalWrite(OUTpin, 0); // Met la broche OUTpin à 0 pour désactiver la sortie
    Serial.printf("zone morte : %d \n", zmdem());
}

void loop()
{

    Position = encoder.getCount() / 2; // Lit la valeur de l'encodeur et divise par 2 pour obtenir la position réelle
    int capt_cny = analogRead(CNYpin);
    /*if (capt_cny == 4095)
    {
        encoder.setCount(0);
    }
    */
    pot = analogRead(potPin); // Lit la valeur du potentiomètre

    Bp2 = digitalRead(Bp2Pin); // Lit l'état du bouton Bp2
    Bp1 = digitalRead(Bp1Pin); // Lit l'état du bouton Bp1
    Bp0 = digitalRead(Bp0Pin); // Lit l'état du bouton Bp0
    if (Bp2 == 0)
    {                     // Si le bouton Bp2 est appuyé
        mot_on = !mot_on; // Inverse l'état du moteur (ON/OFF)
        delay(500);       // Ajoute un délai pour éviter les rebonds du bouton
    }
    if (Bp1 == 0)
    {                         // Si le bouton Bp1 est appuyé
        mot_sens = !mot_sens; // Définit le sens du moteur
        delay(500);           // Ajoute un délai pour éviter les rebonds du bouton
    }
    if (Bp0 == 0)
    { // Si le bouton Bp0 est appuyé
        delay(500);
    }

    moteurONOFF(mot_on, mot_sens, pot * 100 / 4095); // Contrôle l'état du moteur en fonction des boutons et du potentiomètre

    lcd.setCursor(0, 1);                                     // Positionne le curseur sur la deuxième ligne de l'écran LCD
    lcd.printf("%1d %1d %1d vit:%.1f    ", Bp2, Bp1, Bp0, vitesse_filtre); // Affiche la valeur du potentiomètre sur l'écran LCD
    //Serial.printf("pot :  %d \n", pot * 100 / 4095);
    //Serial.printf("compteur :  %d \n", Position);
}

void raz_balayeur()
{
    Serial.printf("raz \n");
    int capt_cny = analogRead(CNYpin);
    int capt_moteur = encoder.getCount() / 2;
    int vitesseraz = 35;
    if (capt_moteur > 210)
    {
        digitalWrite(SensPin, 0);
    }
    else if (capt_moteur < 0)
    {
        digitalWrite(SensPin, 1);
    }
    while (capt_cny != 4095)
    {
        ledcWrite(pwmPin, vitesseraz * 2048 / 100);
        capt_cny = analogRead(CNYpin);
    }
    ledcWrite(pwmPin, 0);
    Serial.printf("raz ok \n");

    return;
}
void aller(int position)
{
    Serial.printf("aller à : %d \n", position);
    int capt_moteur = encoder.getCount() / 2;
    int vitessevoyage = 35;
    int PosAtteindre = position * 52;
    if (capt_moteur < (PosAtteindre - 210))
    {
        digitalWrite(SensPin, 0);
    }
    else if (capt_moteur > (PosAtteindre - 210))
    {
        digitalWrite(SensPin, 1);
    }
    while (capt_moteur > PosAtteindre + 10 || capt_moteur < PosAtteindre - 10)
    {
        ledcWrite(pwmPin, vitessevoyage * 2048 / 100);
        capt_moteur = encoder.getCount() / 2;
    }
    ledcWrite(pwmPin, 0);
    Serial.printf("aller ok \n");

    return;
}

// Fonction pour contrôler l'état du moteur
void moteurONOFF(bool etat, bool sens, int vitesse)
{ // (On = 1, Off = 0), le sens de rotation (sens = 1 pour sens horaire, sens = 0 pour sens antihoraire) et la vitesse (vitesse = 0 à 100)
    if (etat == true)
    {
        digitalWrite(ONOFFPin, 1);
        ledcWrite(pwmPin, vitesse * 2048 / 100);
        digitalWrite(SensPin, sens);
    }
    else
    {
        digitalWrite(ONOFFPin, 0);
        ledcWrite(pwmPin, 0);
    }
}

void vTaskPeriodique(void *pvParameters)
{
    float vitesseTrMin = 0;
    TickType_t xLastWakeTime;
    // Lecture du nombre de ticks au démarrage de la tache
    xLastWakeTime = xTaskGetTickCount();
    encoder.attachFullQuad(EncoderPinA, EncoderPinB);
    

    while (1)
    {
        // ---- travail periodique : mesure, calcul, commande ----
        compteur = encoder.getCount();
        int delta = compteur - compteur2;
        float alpha = 0.9; // Coefficient de filtrage (0 < alpha < 1)
        float vitesseTrMin = delta * 60.0f * 1000.0f / (420.0f * 20.0f);
        vitesse_filtre = alpha * vitesse_filtre + (1.0f - alpha) * vitesseTrMin;
        //Serial.printf("vitesse : %.1f tr/min\n", vitesseTrMin);
        compteur2 = compteur;
        // Endort la tache jusqu'a la prochaine echeance.
        // La periode est ici de 20 ms (50 Hz).
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(20));
    }
}

int zmdem(){
    int vitesse = 10;
    moteurONOFF(1, 1, vitesse);
    while ((vitesse_filtre < 0.2) && (vitesse > -0.2)){
        vitesse += 1;
        moteurONOFF(1, 1, vitesse);
        delay(50);
    }
    return vitesse;
}