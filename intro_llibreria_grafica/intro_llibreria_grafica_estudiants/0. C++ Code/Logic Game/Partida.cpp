#include "Partida.h"
#include "InfoJoc.h"
#include "GraphicManager.h"

Partida::Partida()
{
    m_fiPartida = false;
    m_temps = 0.0;
    m_puntuacio = 0;
    m_vel = 1.0;
    m_nivell = 1;
    m_joc.apareixFigura();
}

void Partida::inicialitza()
{
    m_fiPartida = m_joc.apareixFigura();
}

void Partida::actualitzaNormal(double deltaTime)
{
    int nFilesEliminades;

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
    else
    {
        if (Keyboard_GetKeyTrg(KEYBOARD_DOWN))
        {
            m_joc.giraFigura(GIR_ANTI_HORARI);
        }
    }


    if (Keyboard_GetKeyTrg(KEYBOARD_SPACE))
    {
        nFilesEliminades = m_joc.colocaFigura();
        actualitzaPunts(nFilesEliminades);
        m_fiPartida = m_joc.apareixFigura();
        m_temps = 0.0;
    }
    else
    {
        m_temps += deltaTime;
        if (m_temps > m_vel)
        {
            nFilesEliminades = m_joc.baixaFigura();
            if (nFilesEliminades != -1)
            {
                m_fiPartida = m_joc.apareixFigura();
                actualitzaPunts(nFilesEliminades);
            }
            m_temps = 0.0;
        }
    }
}

void Partida::actualitza(double deltaTime)
{
    if (!m_fiPartida)
    {
        actualitzaNormal(deltaTime);
    }

    GraphicManager::getInstance()->drawSprite(GRAFIC_FONS, 0, 0, false);
    m_joc.dibuixaPartida();

    string punts = "Puntuacio: " + to_string(m_puntuacio);
    string nivell = "Nivell: " + to_string(m_nivell);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, PUNTS_X, PUNTS_Y, 0.8, punts);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, NIVELL_X, NIVELL_Y, 0.8, nivell);
    if (m_fiPartida)
    {
        string msgFinal = "GAME OVER";
        GraphicManager::getInstance()->drawFont(FONT_WHITE_30, FI_JOC_X, FI_JOC_Y, 1.8, msgFinal);

    }
}

void Partida::actualitzaPunts(int nFilesCompletades)
{
    if (nFilesCompletades == 0)
        m_puntuacio += PUNTS_FIGURA;
    else
    {
        switch (nFilesCompletades)
        {
        case 1: 
            m_puntuacio += PUNTS_FILA;
            break;
        case 2:
            m_puntuacio += DOBLE_FILA;
            break;
        case 3:
            m_puntuacio += TRIPLE_FILA;
            break;
        case 4:
            m_puntuacio += QUADRUPLE_FILA;
            break;
        }
    }
    if (m_puntuacio > (m_nivell * CANVI_NIVELL))
    {
        m_nivell += 1;
        m_vel *= CANVI_VELOCITAT;
    }
}

