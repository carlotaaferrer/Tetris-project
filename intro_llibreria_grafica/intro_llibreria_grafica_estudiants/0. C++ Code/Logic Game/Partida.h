#ifndef PARTIDA_H
#define PARTIDA_H

#include <stdio.h>
#include <string>
#include "InfoJoc.h"
#include "Figura.h"
#include "Joc.h"

const int PUNTS_FIGURA = 10;
const int PUNTS_FILA = 100;
const int DOBLE_FILA = 50;
const int TRIPLE_FILA = 75;
const int QUADRUPLE_FILA = 100;

const int CANVI_NIVELL = 200;
const double VELOCITAT_INICIAL = 1.0;
const double CANVI_VELOCITAT = 0.75;

typedef enum
{
    MODE_NORMAL,
    MODE_TEST
} ModeJoc;

class Partida 
{
public:
    Partida();
    
    void actualitzaNormal(double deltaTime);
    void inicialitza();
    void actualitza(double deltaTime);
    void actualitzaPunts(int nFilesEliminades);
private:
    double m_temps;
    Joc m_joc;
    ModeJoc m_mode;
    int m_puntuacio;
    int m_nivell;
    double m_vel;
    bool m_fiPartida;
};

#endif 
