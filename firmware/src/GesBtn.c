// GesPec12.c  Canevas pour réalisation  
// C. HUBER    09/02/2015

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

#include "GesBtn.h"
#include "Mc32Debounce.h"
#include "bsp.h"

// Descripteur des sinaux
S_SwitchDescriptor DescrS9;
//S_SwitchDescriptor DescrS8;
//S_SwitchDescriptor DescrS7;
//S_SwitchDescriptor DescrS6;

// Structure pour les traitement des Boutons
S_Btn_Descriptor S9;
//S_Btn_Descriptor S8;
//S_Btn_Descriptor S7;
//S_Btn_Descriptor S6;



void ScanBtn (bool ValS9/*,bool ValS8,bool ValS7,bool ValS6*/){
   // Traitement antirebond sur S9, S8, S7, S6
   DoDebounce (&DescrS9, ValS9);
//   DoDebounce (&DescrS8, ValS8);
//   DoDebounce (&DescrS7, ValS7);
//   DoDebounce (&DescrS6, ValS6);
   
/*******************BOUTON S9************************/
   //gestion de l'appuie sur bouton 
    if(DebounceIsPressed(&DescrS9)){
        S9.PressDuration += 1;
        if(BtnNoActivity()){
            BtnClearInactivity();
        } else {
            S9.InactivityDuration = 0;
        }
    } 
    if(DebounceIsReleased(&DescrS9)){
        DebounceClearPressed(&DescrS9);
        DebounceClearReleased(&DescrS9);
        if(S9.PressDuration < S9_PRESS_DURATION){
            S9.OK = 1;                              //appuie simple
        } else {
            S9.ESC = 1;                             //appuie prolongee
        }
        S9.PressDuration = 0;
        if(BtnNoActivity()){
            BtnClearInactivity();
        } else {
            S9.InactivityDuration = 0;
        }
    }  
    // Gestion inactivité
    if(S9.InactivityDuration < S9_MAX_INACTIVITY_DELAY){
        S9.InactivityDuration += 1;
    } else {
        S9.NoActivity = 1;
    } 
   
/*******************BOUTON S8************************/
   /*
   //gestion de l'appuie sur bouton 
    if(DebounceIsPressed(&DescrS8)){
        S8.PressDuration += 1;
        if(BtnNoActivity(&S8)){
            BtnClearInactivity(&S8);
        } else {
            S8.InactivityDuration = 0;
        }
    } 
    if(DebounceIsReleased(&DescrS8)){
        DebounceClearPressed(&DescrS8);
        DebounceClearReleased(&DescrS8);
        if(S8.PressDuration < S8_PRESS_DURATION){
            S8.OK = 1;                              //appuie simple
        } else {
            S8.ESC = 1;                             //appuie prolongee
        }
        S8.PressDuration = 0;
        if(BtnNoActivity(&S8)){
            BtnClearInactivity(&S8);
        } else {
            S8.InactivityDuration = 0;
        }
    }
    // Gestion inactivité
    if(S8.InactivityDuration < S8_MAX_INACTIVITY_DELAY){
        S8.InactivityDuration += 1;
    } else {
        S8.NoActivity = 1;
    } 
   */
   
/*******************BOUTON S7************************/
   /*
   //gestion de l'appuie sur bouton 
    if(DebounceIsPressed(&DescrS7)){
        S7.PressDuration += 1;
        if(BtnNoActivity(&S7)){
            BtnClearInactivity(&S7);
        } else {
            S7.InactivityDuration = 0;
        }
    } 
    if(DebounceIsReleased(&DescrS7)){
        DebounceClearPressed(&DescrS7);
        DebounceClearReleased(&DescrS7);
        if(S7.PressDuration < S7_PRESS_DURATION){
            S7.OK = 1;                              //appuie simple
        } else {
            S7.ESC = 1;                             //appuie prolongee
        }
        S7.PressDuration = 0;
        if(BtnNoActivity(&S7)){
            BtnClearInactivity(&S7);
        } else {
            S7.InactivityDuration = 0;
        }
    }
    // Gestion inactivité
    if(S7.InactivityDuration < S7_MAX_INACTIVITY_DELAY){
        S7.InactivityDuration += 1;
    } else {
        S7.NoActivity = 1;
    } 
   */
   
/*******************BOUTON S6************************/
   /*
   //gestion de l'appuie sur bouton 
    if(DebounceIsPressed(&DescrS6)){
        S6.PressDuration += 1;
        if(BtnNoActivity(&S6)){
            BtnClearInactivity(&S6);
        } else {
            S6.InactivityDuration = 0;
        }
    } 
    if(DebounceIsReleased(&DescrS6)){
        DebounceClearPressed(&DescrS6);
        DebounceClearReleased(&DescrS6);
        if(S6.PressDuration < S6_PRESS_DURATION){
            S6.OK = 1;                              //appuie simple
        } else {
            S6.ESC = 1;                             //appuie prolongee
        }
        S6.PressDuration = 0;
        if(BtnNoActivity(&S6)){
            BtnClearInactivity(&S6);
        } else {
            S6.InactivityDuration = 0;
        }
    }
    // Gestion inactivité
    if(S6.InactivityDuration < S6_MAX_INACTIVITY_DELAY){
        S6.InactivityDuration += 1;
    } else {
        S6.NoActivity = 1;
    } 
    */
   
}   //ScanBtn

void BtnInit (void)
{
   // Initialisation des descripteurs de touches Pec12
    DebounceInit(&DescrS9);
//   DebounceInit(&DescrS8);
//   DebounceInit(&DescrS7);
//   DebounceInit(&DescrS6);
   
   // Init de la structure S9
    S9.OK = 0;              // événement action OK
    S9.ESC = 0;             // événement action ESC
    S9.NoActivity = 0;      // Indication d'activité
    S9.PressDuration = 0;   // Pour durée pression du P.B.
    S9.InactivityDuration = 0; // Durée inactivité
    
/*
   // Init de la structure S8
    S8.OK = 0;              // événement action OK
    S8.ESC = 0;             // événement action ESC
    S8.NoActivity = 0;      // Indication d'activité
    S8.PressDuration = 0;   // Pour durée pression du P.B.
    S8.InactivityDuration = 0; // Durée inactivité
    
   // Init de la structure S7
    S7.OK = 0;              // événement action OK
    S7.ESC = 0;             // événement action ESC
    S7.NoActivity = 0;      // Indication d'activité
    S7.PressDuration = 0;   // Pour durée pression du P.B.
    S7.InactivityDuration = 0; // Durée inactivité
    
   // Init de la structure S6
    S6.OK = 0;              // événement action OK
    S6.ESC = 0;             // événement action ESC
    S6.NoActivity = 0;      // Indication d'activité
    S6.PressDuration = 0;   // Pour durée pression du P.B.
    S6.InactivityDuration = 0; // Durée inactivité
*/ 
 } // BtnInit

/*
//       BtnIsOK         true indique action OK
bool BtnIsOK    (S_Btn_Descriptor *pBtn) {
   return (pBtn->OK);
}

//       BtnIsESC        true indique action ESC
bool BtnIsESC    (S_Btn_Descriptor *pBtn) {
   return (pBtn->ESC);
}

//       BtnNoActivity   true indique abscence d'activité sur un Bouton
bool BtnNoActivity    (S_Btn_Descriptor *pBtn) {
   return (pBtn->NoActivity);
}

//       BtnClearOK      annule indication action OK
void BtnClearOK   (S_Btn_Descriptor *pBtn) {
   pBtn->OK = 0;
}

//       BtnClearESC     annule indication action ESC
void BtnClearESC   (S_Btn_Descriptor *pBtn) {
   pBtn->ESC = 0;
}

void BtnClearInactivity   (S_Btn_Descriptor *pBtn) {
  pBtn->NoActivity = 0;
  pBtn->InactivityDuration = 0;
}
*/

//       BtnIsOK         true indique action OK
bool BtnIsOK    (void) {
   return (S9.OK);
}

//       BtnIsESC        true indique action ESC
bool BtnIsESC    (void) {
   return (S9.ESC);
}

//       BtnNoActivity   true indique abscence d'activité sur un Bouton
bool BtnNoActivity    (void) {
   return (S9.NoActivity);
}

//       BtnClearOK      annule indication action OK
void BtnClearOK   (void) {
   S9.OK = 0;
}

//       BtnClearESC     annule indication action ESC
void BtnClearESC   (void) {
   S9.ESC = 0;
}

void BtnClearInactivity   (void) {
  S9.NoActivity = 0;
  S9.InactivityDuration = 0;
}


/* *****************************************************************************
 End of File
 */







/*******************BOUTON S9************************/
/*
   //gestion de l'appuie sur bouton 
    if(DebounceIsPressed(&DescrS9)){
        S9.PressDuration += 1;
        if(BtnNoActivity(&S9)){
            BtnClearInactivity(&S9);
        } else {
            S9.InactivityDuration = 0;
        }
    } 
    if(DebounceIsReleased(&DescrS9)){
        DebounceClearPressed(&DescrS9);
        DebounceClearReleased(&DescrS9);
        if(S9.PressDuration < S9_PRESS_DURATION){
            S9.OK = 1;                              //appuie simple
        } else {
            S9.ESC = 1;                             //appuie prolongee
        }
        S9.PressDuration = 0;
        if(BtnNoActivity(&S9)){
            BtnClearInactivity(&S9);
        } else {
            S9.InactivityDuration = 0;
        }
    }  
    // Gestion inactivité
    if(S9.InactivityDuration < S9_MAX_INACTIVITY_DELAY){
        S9.InactivityDuration += 1;
    } else {
        S9.NoActivity = 1;
    } 
 */
