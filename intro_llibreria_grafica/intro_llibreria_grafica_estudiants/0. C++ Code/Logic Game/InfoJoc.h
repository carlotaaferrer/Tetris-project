#ifndef INFO_JOC_H
#define INFO_JOC_H

typedef enum
{
    TECLA_ESQUERRA,
    TECLA_DRETA,
    TECLA_AMUNT,
    TECLA_ABAIX,
    TECLA_ESPAI,
    TECLA_ESCAPE,
    NO_TECLA
} TipusTecla;

const int N_TIPUS_FIGURES = 7;

// Tamany de la pantalla gràfica
const int SCREEN_SIZE_X = 600;
const int SCREEN_SIZE_Y = 700;

// Mida dels quadrats que formen el tauler
const int MIDA_QUADRAT = 26;

// Tamany del tauler
const int N_FILES_TAULER = 21;
const int N_COL_TAULER = 11;

// Posició del tauler a la pantalla
const int POS_X_TAULER = 120;
const int POS_Y_TAULER = 100;

//Posició missatge final de partida
const int FI_JOC_X = 120;
const int FI_JOC_Y = 300;

//Posició missatge Puntuació
const int PUNTS_X = 120;
const int PUNTS_Y = 50;

//Posició missatge Nivell
const int NIVELL_X = 300;
const int NIVELL_Y = 50;

#endif