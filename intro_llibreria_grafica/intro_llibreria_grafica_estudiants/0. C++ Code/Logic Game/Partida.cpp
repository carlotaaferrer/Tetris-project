#include "Partida.h"
#include "InfoJoc.h"
#include "GraphicManager.h"

Partida::Partida()
{
    m_temps = 0.0;
    m_puntuacio = 0;
    m_vel = 1.0;
    m_nivell = 1;
    m_joc.apareixFigura();
}

void Partida::actualitza(double deltaTime)
{

    GraphicManager::getInstance()->drawSprite(GRAFIC_FONS, 0, 0, false);

    


}

