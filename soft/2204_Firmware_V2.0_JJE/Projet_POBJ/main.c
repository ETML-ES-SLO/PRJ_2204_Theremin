/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.c

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: File Scope or Global Data                                         */
/* ************************************************************************** */
/* ************************************************************************** */

/*  A brief description of a section can be given directly below the section
    banner.
 */

/* ************************************************************************** */
/** Descriptive Data Item Name

  @Summary
    Brief one-line summary of the data item.
    
  @Description
    Full description, explaining the purpose and usage of data item.
    <p>
    Additional description in consecutive paragraphs separated by HTML 
    paragraph breaks, as necessary.
    <p>
    Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.
    
  @Remarks
    Any additional remarks
 */
//#include <xc.h> // include processor files - each processor file is guarded. 
#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "configuration_bitsSettings.h"
#include "hardware.h"

#define LED_DS1      LATEbits.LATE2
#define LED_BAT_RED  LATEbits.LATE1
#define LED_BAT_GRN  LATEbits.LATE0
#define BAT_READ     LATAbits.LATA0

// Variables globales (volatile = modifiées en tâche de fond par l'interruption)
volatile uint16_t temps_depart = 0;
volatile uint16_t temps_fin = 0;
volatile uint8_t  mesure_prete = 0;

// Variables globales pour l'audio
volatile uint8_t  amplitude_audio = 0;
volatile uint16_t distance_actuelle = 0;
volatile uint8_t  son_active = 0;

// ==============================================================================
// ROUTINE D'INTERRUPTION (Génération du Signal Carré en tâche de fond)
// ==============================================================================
void __interrupt() ISR(void) 
{
    if (PIR1bits.TMR2IF) 
    {
        PIR1bits.TMR2IF = 0; // Acquittement de l'interruption
        
        if (son_active) 
        {
            // État statique pour alterner entre le haut et le bas de l'onde
            static uint8_t etat_onde = 0;
            
            if (etat_onde == 0) 
            {
                DAC_Write(255); // Amplitude maximale
                etat_onde = 1;
            } 
            else 
            {
                DAC_Write(0);   // Amplitude minimale
                etat_onde = 0;
            }
        }
        else 
        {
            DAC_Write(0); // Mode silence si la main est hors zone
        }
    }
}

// ==============================================================================
// FONCTION DE MESURE DU CAPTEUR (POLLING)
// ==============================================================================
uint16_t Mesurer_Distance_Horizontal(void)
{
    uint16_t timeout;

    // 1. Envoi de l'impulsion Trigger (10 µs)
    TRIG_H = 1;
    __delay_us(10);
    TRIG_H = 0;

    // 2. Attente que l'écho passe à l'état HAUT (avec sécurité)
    timeout = 0;
    while(ECHO_H == 0)
    {
        timeout++;
        if(timeout > 8000)
        {
            return 0; // Erreur : Le capteur ne répond pas
        }
    }

    // 3. L'écho vient de monter, le chronomètre est remis à 0
    TMR1 = 0;
    PIR1bits.TMR1IF = 0; // Effacement du drapeau de débordement du Timer1

    // 4. Attente que l'écho retombe à l'état BAS (fin du retour sonore)
    while(ECHO_H == 1)
    {
        // Si le chronomètre dépasse 1 (soit 131 ms), l'obstacle est trop loin
        if(PIR1bits.TMR1IF == 1) 
        {
            return 0; 
        }
    }

    // 5. Calcul de la distance
    // Le Timer1 avance de 1 tick toutes les 2µs. 
    // Formule : Distance = (ticks * 2) / 58 => Distance = ticks / 29
    return (TMR1 / 29);
}

// ==============================================================================
// PROGRAMME PRINCIPAL
// ==============================================================================
void main(void) 
{
    Init_Hardware();

    while(1) 
    {
        // 1. Mesure de la distance de la main
        distance_actuelle = Mesurer_Distance_Horizontal();

        // 2. Traitement et conversion de la distance en fréquence
        if (distance_actuelle >= 2 && distance_actuelle <= 30) 
        {
            son_active = 1;
            LED_DS1 = 1; // La LED rouge s'allume
            
            // --- NOUVEAU MAPPING SÉCURISÉ SANS DÉBORDEMENT ---
            // On utilise un multiplicateur de 4 et un offset de 110 :
            // À 2 cm  -> 2 * 4 + 110 = 118 (Fréquence aiguë, safe pour le CPU)
            // À 30 cm -> 30 * 4 + 110 = 230 (Fréquence grave, max 230, reste sous 255 !)
            uint16_t calcul_pr2 = (distance_actuelle * 4) + 110;
            
            // Sécurité absolue (clamping) : on bride logiciellement les valeurs
            if (calcul_pr2 < 110) 
            {
                calcul_pr2 = 110;
            }
            if (calcul_pr2 > 240) 
            {
                calcul_pr2 = 240;
            }
            
            PR2 = (uint8_t)calcul_pr2; // Transfert final sans aucun risque de wrap-around
        } 
        else 
        {
            son_active = 0; 
            LED_DS1 = 0;
        }    
    }
}