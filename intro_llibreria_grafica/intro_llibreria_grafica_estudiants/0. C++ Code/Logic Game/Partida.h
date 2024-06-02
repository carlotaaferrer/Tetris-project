#ifndef PARTIDA_H
#define PARTIDA_H

#include <stdio.h>
#include <string>
#include "InfoJoc.h"
#include "Figura.h"
#include "Joc.h"

using namespace std;

typedef enum
{
    MODE_NORMAL,
    MODE_TEST
} ModeJoc;

class Partida 
{
public:
    Partida();
    
    void actualitza(double deltaTime);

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
