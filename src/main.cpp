#include <Arduino.h>
#include "rgb_lcd.h"

const int potPin = 33;

rgb_lcd lcd;

int pot = 0;
void setup() {
  // Initialise la liaison avec le terminal
  Serial.begin(115200);

  // Initialise l'écran LCD
  Wire1.setPins(15, 5);
  lcd.begin(16, 2, LCD_5x8DOTS, Wire1);
  lcd.setCursor(0, 0);
  lcd.printf("Trieur de balles");
}

void loop() {
    Serial.printf("Analog :  %d \n", pot); // Affiche la valeur du potentiomètre sur le terminal
    pot = analogRead(potPin); // Lit la valeur du potentiomètre
    lcd.setCursor(0, 1); // Positionne le curseur sur la deuxième ligne de l'écran LCD
    lcd.printf("pot : %4d", pot);// Affiche la valeur du potentiomètre sur l'écran LCD
}
