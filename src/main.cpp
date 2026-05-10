#include <stdio.h>
#include <stdlib.h>
#include <util/delay.h>

// VOS BIBLIOTHEQUES
#include "HD44780.hpp"
#include "libADC.hpp"
#include "uart_buffer.hpp"

// --- Variables du jeu ---
int sequence[50];       // Tableau pour mémoriser la séquence (max 50 tours)
int level = 0;          // Niveau actuel

// Définition des boutons (Constantes) 
const int btnNONE   = 0;
const int btnRIGHT  = 1;
const int btnUP     = 2;
const int btnDOWN   = 3;
const int btnLEFT   = 4;
const int btnSELECT = 5;

// Prototypes des fonctions 
int read_LCD_buttons();
void showDirection(int dir);
void gameOver();

int main() {
    // Initialisation des modules
    uart_init(9600, 0); // Port série
    LCD_Initalize();    // Écran LCD 
    ADC_Init();         // Convertisseur Analogique

    // Écran d'accueil
    LCD_Clear();
    LCD_WriteText("Simon Says Game"); 
    LCD_GoTo(0, 1); 
    LCD_WriteText("Press SELECT");

    // Attente du bouton SELECT pour démarrer
    while(read_LCD_buttons() != btnSELECT) {
        _delay_ms(50);
    }
    _delay_ms(1000); 

    // Initialisation du générateur de nombres aléatoires 
    srand(ADC_conversion()); 

    // BOUCLE PRINCIPALE DU JEU (Main Loop) 
    while (1) {
        // Générer une nouvelle étape (Chiffre aléatoire 1 à 4)
        sequence[level] = (rand() % 4) + 1; 
        level++;

        // Montrer la séquence au joueur
        LCD_Clear();
        LCD_WriteText("Memorize...");
        _delay_ms(500);
      
        for (int i = 0; i < level; i++) {
            LCD_GoTo(0, 1);
            showDirection(sequence[i]); // Affiche HAUT, BAS, etc.
            _delay_ms(600);             // Temps d'affichage
            LCD_GoTo(0, 1);
            LCD_WriteText("                "); // Efface la ligne pour clignoter
            _delay_ms(300);
        }

        // Au tour du joueur de jouer
        LCD_Clear();
        LCD_WriteText("Your Turn!");
      
        for (int i = 0; i < level; i++) {
            int buttonRead = btnNONE;
            
            // Attente que le joueur appuie sur un bouton
            while(buttonRead == btnNONE) {
                 buttonRead = read_LCD_buttons();
            }
            
            // Feedback visuel (montre ce que le joueur a appuyé)
            LCD_GoTo(0, 1);
            showDirection(sequence[i]); 
            
            // Vérification : Le bouton est-il correct ?
            if (buttonRead == sequence[i]) {
                 // C'est correct !
                 _delay_ms(200);
                 while(read_LCD_buttons() != btnNONE); // Anti-rebond (attendre le relâchement)
                 _delay_ms(200);
                 LCD_GoTo(0, 1);
                 LCD_WriteText("                "); 
            } else {
                 // Erreur -> Fin de partie
                 gameOver(); 
            }
        }

        // D. Niveau terminé avec succès
        LCD_Clear();
        LCD_WriteText("Good Job!");
        _delay_ms(800);
    }

    return 0;
}

// Fonctions Utilitaires 

// Lit les boutons via votre librairie ADC
int read_LCD_buttons() {
    int val = ADC_conversion(); // Appel de votre fonction .hpp

    // Seuils de tension standards pour le LCD Keypad Shield
    if (val > 1000) return btnNONE;
    if (val < 50)   return btnRIGHT;  
    if (val < 195)  return btnUP; 
    if (val < 380)  return btnDOWN; 
    if (val < 555)  return btnLEFT; 
    if (val < 790)  return btnSELECT;   
    return btnNONE; 
}

// Affiche la direction en texte 
void showDirection(int dir) {
    if(dir == btnUP)    LCD_WriteText("UP     ^");
    if(dir == btnDOWN)  LCD_WriteText("DOWN   v");
    if(dir == btnLEFT)  LCD_WriteText("LEFT   <");
    if(dir == btnRIGHT) LCD_WriteText("RIGHT  >");
}

// Gestion de la fin de partie
void gameOver() {
    LCD_Clear();
    LCD_WriteText("GAME OVER!");
    LCD_GoTo(0, 1);
    LCD_WriteText("Score: ");
    
    // Convertit le score (int) en texte pour l'afficher
    char buffer[10];
    itoa(level - 1, buffer, 10); 
    LCD_WriteText(buffer);

    // Boucle infinie : on bloque ici jusqu'au Reset physique
    while(1); 
}