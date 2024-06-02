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
    bool arribaAbaix = false;

    if (Keyboard_GetKeyTrg(KEYBOARD_RIGHT))
    {
        m_joc.mouFigura(1);
    }
    else
    {
        if (Keyboard_GetKeyTrg(KEYBOARD_LEFT))
        {
            m_joc.mouFigura(-1);
        }
    }

    if (Keyboard_GetKeyTrg(KEYBOARD_UP))
    {
        m_joc.giraFigura(GIR_HORARI);
    }

    if (Keyboard_GetKeyTrg(KEYBOARD_DOWN))
    {
        m_joc.giraFigura(GIR_ANTI_HORARI);
    }

    if (Keyboard_GetKeyTrg(KEYBOARD_DOWN))
    {
        int filesBaixades = m_joc.baixaFigura();
    }
    else
    {
        m_temps = m_temps + deltaTime;
        if (m_temps > m_vel)
        {
            int filesBaixades = m_joc.baixaFigura();
            m_temps = 0.0;
        }
    }

    GraphicManager::getInstance()->drawSprite(GRAFIC_FONS, 0, 0, false);

    m_joc.dibuixaPartida();



}

