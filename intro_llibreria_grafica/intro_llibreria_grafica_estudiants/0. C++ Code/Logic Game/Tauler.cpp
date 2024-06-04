#include "Tauler.h"
#include "GraphicManager.h"
#include "InfoJoc.h"
#include <iostream>
using namespace std;

void Tauler::dibuixaTauler()
{
    GraphicManager::getInstance()->drawSprite(GRAFIC_TAULER, POS_X_TAULER, POS_Y_TAULER, false);

    for (int i = 0; i < MAX_FILA; i++)
    {
        for (int j = 0; j < MAX_COL; j++)
        {
            if (m_tauler[i][j + 2] != COLOR_NEGRE)
            {
                GraphicManager::getInstance()->drawSprite(IMAGE_NAME(m_tauler[i][j + 2] + 1), POS_X_TAULER + (j + 1) * MIDA_QUADRAT, POS_Y_TAULER + (i)*MIDA_QUADRAT, false);

            }
        }
    }
}

void Tauler::dibuixaFigura(const Figura& figura)
{
    int posicioActual[MAX_ALCADA][MAX_AMPLADA];
    int fila = figura.getFila() - 1;
    int columna = figura.getColumna() + 1;

    ColorFigura colorFigura = figura.getColor();
    figura.getPosicioActual(posicioActual);

    for (int i = 0; i < figura.getAlcada(); i++)
    {
        for (int j = 0; j < figura.getLlargada(); j++)
        {
            if (posicioActual[i][j] > 0)
            {
                m_tauler[fila][columna] = colorFigura;
            }
            columna++;
        }
        fila++;
    }
}

Tauler::Tauler()
{
    for (int i = 0; i < MAX_FILA; i++)
    {
        m_tauler[i][0] = NO_COLOR;
        m_tauler[i][1] = NO_COLOR;
        m_tauler[i][MAX_COL + 2] = NO_COLOR;
        m_tauler[i][MAX_COL + 3] = NO_COLOR;

        for (int j = 0; j < MAX_COL; j++)
        {
            m_tauler[i][j + 2] = COLOR_NEGRE;
        }
    }

    for (int j = 0; j < MAX_COL + 4; j++)
    {
        m_tauler[MAX_FILA][j] = NO_COLOR;
        m_tauler[MAX_FILA + 1][j] = NO_COLOR;
    }

    for (int i = 0; i < MAX_FILA; i++)
    {
        m_casellesLliures[i] = MAX_COL;
    }
}

void Tauler::inicialitzaTauler(ColorFigura tauler[MAX_FILA][MAX_COL])
{
    for (int i = 0; i < MAX_FILA; i++)
    {
        m_casellesLliures[i] = MAX_COL;
    }
    for (int i = 0; i < MAX_FILA; i++)
    {
        for (int j = 0; j < MAX_COL; j++)
        {
            m_tauler[i][j + 2] = tauler[i][j];

            if (tauler[i][j] != COLOR_NEGRE)
            {
                m_casellesLliures[i]--;
            }
        }
    }
}

int Tauler::colocaFigura(const Figura& figura)
{
    int posicioActual[MAX_ALCADA][MAX_AMPLADA];
    int filesCompletades = 0;

    figura.getPosicioActual(posicioActual);
    ColorFigura color = figura.getColor();

    for (int i = 0; i < figura.getAlcada(); ++i)
    {
        for (int j = 0; j < figura.getLlargada(); ++j)
        {
            if (posicioActual[i][j] != 0)
            {
                int filaTauler = figura.getFila() + i - 1;  //es resta -1 perque hem de tenir en compte les vores del tauler
                int colTauler = figura.getColumna() + j + 1;  //es suma +1 perque hem de tenir en compte les vores (en aquest cas son columnes) del tauler (vam fer marges de 2)

                m_tauler[filaTauler][colTauler] = color;
                m_casellesLliures[filaTauler]--;

                if (m_casellesLliures[filaTauler] == 0)
                {
                    filesCompletades++;
                    eliminaFila(filaTauler);
                }
            }
        }
    }
    return filesCompletades;
}

void Tauler::getValorsTauler(ColorFigura tauler[MAX_FILA][MAX_COL])
{
    for (int i = 0; i < MAX_FILA; i++)
    {
        for (int j = 0; j < MAX_COL; j++)
            tauler[i][j] = m_tauler[i][j + 2];
    }
}

bool Tauler::xocFigura(const Figura& figura)
{
    int posicioActual[MAX_ALCADA][MAX_AMPLADA];
    figura.getPosicioActual(posicioActual);

    for (int i = 0; i < figura.getAlcada(); ++i)
    {
        for (int j = 0; j < figura.getLlargada(); ++j)
        {
            if (posicioActual[i][j] != 0)
            {
                int filaTauler = figura.getFila() + i - 1;
                int colTauler = figura.getColumna() + j + 1;

                if (m_tauler[filaTauler][colTauler] != COLOR_NEGRE)
                {
                    return true;
                }
            }
        }
    }
    return false;
}



void Tauler::eliminaFila(int fila)
{
    if (fila > 0)
    {
        for (int i = fila; i > 0; i--)
        {
            for (int j = 0; j < MAX_COL; j++)
            {
                m_tauler[i][j + 2] = m_tauler[i - 1][j + 2];
            }
            m_casellesLliures[i] = m_casellesLliures[i - 1];
        }
    }

    for (int i = 0; i < MAX_COL; i++)
    {
        m_tauler[0][i + 2] = COLOR_NEGRE;
    }

    m_casellesLliures[0] = MAX_COL;
}




