#include "Tauler.h"
#include <iostream>

using namespace std;

Tauler::Tauler()
{
    for (int i = 0; i < MAX_FILES; i++)
    {
        m_tauler[i][0] = NO_COLOR;
        m_tauler[i][1] = NO_COLOR;
        m_tauler[i][MAX_COLUMNES + 2] = NO_COLOR;
        m_tauler[i][MAX_COLUMNES + 3] = NO_COLOR;
        for (int j = 0; j < MAX_COLUMNES; j++)
            m_tauler[i][j + 2] = COLOR_NEGRE;
    }
    for (int j = 0; j < MAX_COLUMNES + 4; j++)
    {
        m_tauler[MAX_FILES][j] = NO_COLOR;
        m_tauler[MAX_FILES + 1][j] = NO_COLOR;
    }
    for (int i = 0; i < MAX_FILES; i++)
        m_casellesLliures[i] = MAX_COLUMNES;
}

bool Tauler::xocFigura(const Figura& figura)
{
    bool xocFigura = false;
    int posicioActual[MAX_ALCADA][MAX_LLARGADA];
    int filaPosicioActual = 0;
    int filaTauler = figura.getFila() - 1;
    int colPosicioActual = 0;
    int colTauler = figura.getColumna() + 1;
    figura.getPosicioActual(posicioActual);

    while ((!xocFigura) && (filaPosicioActual < figura.getAlcada()))
    {
        while ((!xocFigura) && (colPosicioActual < figura.getLlargada()))
        {
            if ((posicioActual[filaPosicioActual][colPosicioActual] * m_tauler[filaTauler][colTauler]) != 0)
            {
                xocFigura = true;
            }
            colPosicioActual++;
            colTauler++;
        }

        filaPosicioActual++;
        filaTauler++;
    }
    return xocFigura;
}

int Tauler::colocaFigura(const Figura& figura)
{
    int posicioActual[MAX_ALCADA][MAX_LLARGADA];
    int figuresColocades = 0;
    int fila = figura.getFila();
    int columna = figura.getColumna();
    figura.getPosicioActual(posicioActual);

    for (int filaPosicioActual = 0; filaPosicioActual < figura.getAlcada(); filaPosicioActual++)
    {
        for (int columnaPosicioActual = 0; columnaPosicioActual < figura.getLlargada(); columnaPosicioActual++)
        {
            if (posicioActual[filaPosicioActual][columnaPosicioActual])
            {
                m_tauler[figura.getFila()][figura.getColumna()]; //S'ha de ficar -1 o +1??
                m_casellesLliures[figura.getFila()]--;
                if (m_casellesLliures[figura.getFila()] == 0)
                {
                    figuresColocades++;
                    eliminaFila(figura.getFila());
                }
            }
            fila++;
        }
        columna++;
    }
    return figuresColocades;
}

void Tauler::eliminaFila(int fila)
{
    if (fila > 0)
    {
        for (int i = fila; i > 0; i--)
        {
            for (int j = 0; j < MAX_COLUMNES; j++)
            {
                m_tauler[i][j + 2] = m_tauler[i - 1][j + 2];
            }
            m_casellesLliures[i] = m_casellesLliures[i - 1];
        }
    }

    for (int i = 0; i < MAX_COLUMNES; i++)
    {
        m_tauler[0][i + 2] = COLOR_NEGRE;
    }
    m_casellesLliures[0] = MAX_COLUMNES;
}