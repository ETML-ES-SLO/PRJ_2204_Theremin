#include "hardware.h"

// ==============================================================================
// FONCTION D'INITIALISATION DU MATERIEL
// ==============================================================================
void Init_Hardware(void) 
{
    // --- OSCILLATEUR (8 MHz) ---
    OSCCONbits.IRCF = 0b111;  
    OSCCONbits.SCS = 0b00;  
    while(!OSCCONbits.IOFS);
    
    // --- CORRECTIF USB (Libère RC4) ---
    UCONbits.USBEN = 0;  
    UCFGbits.UTRDIS = 1; 
    
    // --- GPIO & NUMÉRIQUE ---
    ADCON1 = 0x0F; 
    CMCON = 0x07;              
    
    // Config de la LED
    TRISEbits.TRISE2 = 0; 
    LED_DS1 = 0;          
    
    // Config du capteur Ultrason Horizontal
    TRISCbits.TRISC0 = 0; // TRIG_H en SORTIE
    TRIG_H = 0;           

    // --- DAC AUDIO (PORTB - Pattes 8, 9, 10, 11) ---
    TRISBbits.TRISB0 = 0; // SDI  (Patte 8) en SORTIE
    TRISBbits.TRISB1 = 0; // SCK  (Patte 9) en SORTIE
    TRISBbits.TRISB2 = 0; // /CS  (Patte 10) en SORTIE
    TRISBbits.TRISB3 = 0; // /LDAC (Patte 11) en SORTIE
    
    // États initiaux au repos :
    DAC_SDI = 0;  
    DAC_SCK = 0; 
    DAC_CS = 1;   // /CS à 1 -> INACTIF (Car actif bas)
    DAC_LDAC = 1; // /LDAC à 1 -> INACTIF (Car actif bas)

    // --- TIMERS ---
    // Timer 1 (Chronomètre pour les ultrasons)
    T1CON = 0b10100001; 
    
    // Timer 2 (Génération Audio avec Prescaler 1:16)
    T2CON = 0b00000110; 
    PR2 = 150;          
    
    // --- CONFIGURATION CRITIQUE DES INTERRUPTIONS ---
    PIR1bits.TMR2IF = 0; // Efface le drapeau du Timer2
    PIE1bits.TMR2IE = 1; // Active l'interruption locale du Timer2
    
    INTCONbits.PEIE = 1; // AUTORISE LES INTERRUPTIONS PÉRIPHÉRIQUES
    INTCONbits.GIE = 1;  // AUTORISE LES INTERRUPTIONS GLOBALES
}

// ==============================================================================
// FONCTION D'ÉCRITURE SUR LE DAC (Gestion Actif Bas validée)
// ==============================================================================
void DAC_Write(uint8_t valeur) 
{
    // Préparation de la trame 16 bits (Config 0x3000 + Donnée décalée)
    uint16_t trame = 0x3000 | ((uint16_t)valeur << 4); 
    
    // 1. /CS passe à 0 -> ACTIF (On démarre la communication SPI)
    DAC_CS = 0; 
    
    // 2. Envoi des 16 bits du plus fort au plus faible
    for (int8_t i = 15; i >= 0; i--) 
    {
        if ((trame >> i) & 0x0001) 
        {
            DAC_SDI = 1;
        } 
        else 
        {
            DAC_SDI = 0;
        }
        
        // Coup d'horloge (Le MCP4901 lit le bit sur le front montant de SCK)
        DAC_SCK = 1;
        DAC_SCK = 0;
    }
    
    // 3. /CS remonte à 1 -> INACTIF (Fin de la trame SPI)
    DAC_CS = 1; 
    
    // 4. IMPULSION SUR /LDAC (Actif Bas)
    /* La ligne est descendue à 0V pour transférer les données du registre tampon 
    *  vers le coeur analogique du DAC, puis on la remonte immédiatement au repos (1). */
    DAC_LDAC = 0; 
    DAC_LDAC = 1; 
}