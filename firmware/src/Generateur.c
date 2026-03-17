// Canevas manipulation GenSig avec menu
// C. HUBER  09/02/2015
// Fichier Generateur.C
// Gestion  du générateur

// Prévu pour signal de 40 echantillons

// Migration sur PIC32 30.04.2014 C. Huber

#include <xc.h>
#include <bsp.h>
#include <math.h>
#include "Generateur.h"
#include "DefMenuGen.h"
#include "Mc32gestSpiDac.h"

// T.P. 2016 100 echantillons
#define MAX_ECH             100
#define DAC_MAX_VALUE       65535
#define DAC_MIN_VALUE       0
#define DAC_MAX_VOLTAGE_MV  10000
#define DAC_MIN_VOLTAGE_MV  -10000

// Param DAC
#define DAC_NUMBER          0

// Param MCU & Timer3
#define MCU_FREQ            80000000
#define TIMER3_PRESCALER    2

// Tableau global pour la génération de signaux
static int32_t tabGen[MAX_ECH];


// Initialisation du  générateur
void  GENSIG_Initialize(S_ParamGen *pParam)
{   
    // Réglage fréquence 
   GENSIG_UpdatePeriode(pParam);
   
   // Gen tableau signal
   GENSIG_UpdateSignal(pParam);
}
  

// Mise à jour de la periode d'échantillonage
void  GENSIG_UpdatePeriode(S_ParamGen *pParam)
{
    uint16_t period = (((MCU_FREQ / pParam->Frequence) /
            TIMER3_PRESCALER) / MAX_ECH) - 1;
    PLIB_TMR_Period16BitSet(TMR_ID_3, period);
}


// Mise à jour du signal (forme, amplitude, offset)
void  GENSIG_UpdateSignal(S_ParamGen *pParam)
{
    const float mvStep = ((float)DAC_MAX_VALUE / 
        (DAC_MAX_VOLTAGE_MV - DAC_MIN_VOLTAGE_MV));
    uint8_t echCounter;
    
    switch(pParam->Forme)
    {
        case(SignalSinus):
        {
            for(echCounter = 0; echCounter <= (MAX_ECH - 1); echCounter++)
            {
                tabGen[echCounter] = (DAC_MAX_VALUE / 2) - 
                        (pParam->Amplitude * mvStep) * 
                        sin((2.0 * M_PI * echCounter) / MAX_ECH) - 
                        (pParam->Offset * mvStep);
                
                // Protections limites
                if(tabGen[echCounter] >= DAC_MAX_VALUE)
                {
                    tabGen[echCounter] = DAC_MAX_VALUE;
                } else if (tabGen[echCounter] <= DAC_MIN_VALUE)
                {
                    tabGen[echCounter] = DAC_MIN_VALUE;
                }
            }
            break;
        }
        case(SignalTriangle):
        {
            for(echCounter = 0; echCounter <= (MAX_ECH - 1); echCounter++)
            {
                tabGen[echCounter] = (DAC_MAX_VALUE / 2) - 
                        (pParam->Amplitude * mvStep) *
                        (1 - 4 * fabs((double)echCounter / MAX_ECH - 0.5)) - 
                        (pParam->Offset * mvStep);
                
                // Protections limites
                if(tabGen[echCounter] >= DAC_MAX_VALUE)
                {
                    tabGen[echCounter] = DAC_MAX_VALUE;
                } else if (tabGen[echCounter] <= DAC_MIN_VALUE)
                {
                    tabGen[echCounter] = DAC_MIN_VALUE;
                }
            }
            break;
        }
        case(SignalDentDeScie):
        {
            for(echCounter = 0; echCounter <= (MAX_ECH - 1); echCounter++)
            {
                tabGen[echCounter] = (DAC_MAX_VALUE / 2)
                        - (pParam->Amplitude * mvStep) * 
                        ((2.0 * echCounter / MAX_ECH) - 1)
                        - (pParam->Offset * mvStep);
                
                // Protections limites
                if(tabGen[echCounter] >= DAC_MAX_VALUE)
                {
                    tabGen[echCounter] = DAC_MAX_VALUE;
                } else if (tabGen[echCounter] <= DAC_MIN_VALUE)
                {
                    tabGen[echCounter] = DAC_MIN_VALUE;
                }
            }
            break;
        }
        case(SignalCarre):
        {
            for(echCounter = 0; echCounter <= (MAX_ECH - 1); echCounter++)
            {
                if(echCounter <= (MAX_ECH / 2))
                {
                    // Signal positif
                    tabGen[echCounter] = (DAC_MAX_VALUE / 2) - 
                            (pParam->Amplitude * mvStep) - (pParam->Offset * mvStep);
                    
                    // Protections limites
                    if (tabGen[echCounter] <= DAC_MIN_VALUE)
                    {
                        tabGen[echCounter] = DAC_MIN_VALUE;
                    }
                }
                else {
                    // Signal négatif
                    tabGen[echCounter] = (DAC_MAX_VALUE / 2) + 
                            (pParam->Amplitude * mvStep) - (pParam->Offset * mvStep);
                    
                    // Protections limites
                    if(tabGen[echCounter] >= DAC_MAX_VALUE)
                    {
                        tabGen[echCounter] = DAC_MAX_VALUE;
                    }
                }
            }
            break;
        }
        default:
        {
            // Vide, pas de retour d'erreur
            break;
        }
    }   
}


// Execution du générateur
// Fonction appelée dans Int timer3 (cycle variable variable)
void  GENSIG_Execute(void)
{
   static uint8_t stepCounterTab = 0;       // N° d'échantillon à lire
   const float mvStep = (65535.0/20000.0);  // Valeur d'un pas en mV
   
   if(stepCounterTab >= 100)
   {
       stepCounterTab = 0;
   }
   // Envoie échantillon au DAC
   SPI_WriteToDac(DAC_NUMBER, tabGen[stepCounterTab]);
   stepCounterTab++;    // Avance d'un échantillon dans le tableau
}
