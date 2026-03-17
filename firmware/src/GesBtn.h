#ifndef _GESBTN_H    
#define _GESBTN_H
// GesPec12.h
// C. HUBER    14/05/2014
// Creation pour migration PIC32MX

// Fonctions pour la gestion du Pec12
//
//
// Principe : Il est nécessaire d'appeler cycliquement la fonction ScanPec12
//            avec un cycle de 1 ms
//
//  Pour la gestion du Pec12, il y a 9 fonctions à disposition :
//       Pec12IsPlus       true indique un nouveau incrément
//       Pec12IsMinus      true indique un nouveau décrément
//       Pec12IsOK         true indique action OK
//       Pec12IsESC        true indique action ESC
//       Pec12NoActivity   true indique abscence d'activité sur PEC12
//  Fonctions pour quittance des indications
//       Pec12ClearPlus    annule indication d'incrément
//       Pec12ClearMinus   annule indication de décrément
//       Pec12ClearOK      annule indication action OK
//       Pec12ClearESC     annule indication action ESC
//
//
//---------------------------------------------------------------------------


// définitions des types qui seront utilisés dans cette application

#include <stdbool.h>
#include <stdint.h>

#define S9_PRESS_DURATION 500
//#define S8_PRESS_DURATION 500
//#define S7_PRESS_DURATION 500
//#define S6_PRESS_DURATION 500

#define S9_MAX_INACTIVITY_DELAY 5000
//#define S8_MAX_INACTIVITY_DELAY 5000
//#define S7_MAX_INACTIVITY_DELAY 5000
//#define S6_MAX_INACTIVITY_DELAY 5000

// structure du descripteur d'un Bouton
typedef struct {
            uint8_t OK  : 1;              // événement action OK
            uint8_t ESC : 1;             // événement action ESC
            uint8_t NoActivity: 1 ;      // Indication de non activité
            uint16_t PressDuration;   // Pour durée pression du P.B.
            uint16_t InactivityDuration;   // Pour durée inactivité
} S_Btn_Descriptor;

void ScanBtn (bool ValS9/*,bool ValS8,bool ValS7,bool ValS6*/);

void BtnInit (void);

/*
//       BtnIsOK         true indique action OK
bool BtnIsOK    (S_Btn_Descriptor *Btn);
//       BtnIsESC        true indique action ESC
bool BtnIsESC    (S_Btn_Descriptor *Btn);
//       BtnNoActivity   true indique abscence d'activité sur PEC12
bool BtnNoActivity    (S_Btn_Descriptor *Btn);

//       BtnClearOK      annule indication action OK
void BtnClearOK   (S_Btn_Descriptor *Btn);
//       BtnClearESC     annule indication action ESC
void BtnClearESC   (S_Btn_Descriptor *Btn);
void BtnClearInactivity   (S_Btn_Descriptor *Btn);
  */

//       BtnIsOK         true indique action OK
bool BtnIsOK    (void);
//       BtnIsESC        true indique action ESC
bool BtnIsESC    (void);
//       BtnNoActivity   true indique abscence d'activité sur PEC12
bool BtnNoActivity    (void);

//       BtnClearOK      annule indication action OK
void BtnClearOK   (void);
//       BtnClearESC     annule indication action ESC
void BtnClearESC   (void);
void BtnClearInactivity   (void);

#endif /* _EXAMPLE_FILE_NAME_H */

/* *****************************************************************************
 End of File
 */
