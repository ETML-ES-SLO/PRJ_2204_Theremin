/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef HARDWARE_H
#define	HARDWARE_H  

// Librairies communes
#include <xc.h>
#include <stdint.h>

// Fréquence du PIC (utile pour __delay_ms)
#define _XTAL_FREQ 8000000

// --- Définition des broches ---
#define LED_DS1      LATEbits.LATE2
#define LED_BAT_RED  LATEbits.LATE1 
#define LED_BAT_GRN  LATEbits.LATE0 
#define BAT_READ     LATAbits.LATA0

// --- CAPTEUR ULTRASON HORIZONTAL ---
#define TRIG_H LATCbits.LATC0  // Sortie (On envoie l'impulsion)
#define ECHO_H PORTCbits.RC4   // Entrée (On lit le retour)

// --- DAC AUDIO (MCP4901) ---
#define DAC_SDI  LATBbits.LATB0 // Patte 8  (Données)
#define DAC_SCK  LATBbits.LATB1 // Patte 9  (Horloge)
#define DAC_CS   LATBbits.LATB2 // Patte 10 (Chip Select)
#define DAC_LDAC LATBbits.LATB3 // Patte 11 (Latch DAC)

// Prototypes
void Init_Hardware(void);
void DAC_Write(uint8_t valeur);
void ADC_Init(void);
uint16_t ADC_Read_AN1(void);
float Lire_Tension_Batterie(void);
void Surveiller_Tension_Batterie(void);

#endif	/* XC_HEADER_TEMPLATE_H */