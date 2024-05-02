#include "Tauler.h"
#include <iostream>

using namespace std;

Tauler::Tauler()
{
    for (int i = 0; i < MAX_FILA; i++)
    {
        m_tauler[i][0] = NO_COLOR;
        m_tauler[i][1] = NO_COLOR;
        m_tauler[i][MAX_COL + 2] = NO_COLOR;
        m_tauler[i][MAX_COL + 3] = NO_COLOR;
        for (int j = 0; j < MAX_COL; j++)
            m_tauler[i][j + 2] = COLOR_NEGRE;
    }
    for (int j = 0; j < MAX_COL + 4; j++)
    {
        m_tauler[MAX_FILA][j] = NO_COLOR;
        m_tauler[MAX_FILA + 1][j] = NO_COLOR;
    }
    for (int i = 0; i < MAX_FILA; i++)
        m_casellesLliures[i] = MAX_COL;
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

bool Tauler::xocFigura(const Figura& figura)
{
    bool xocFigura = false;
    int posicioActual[MAX_ALCADA][MAX_AMPLADA];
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
    int posicioActual[MAX_ALCADA][MAX_AMPLADA];
    int filesColocades = 0;

    ColorFigura color = figura.getColor();
    figura.getPosicioActual(posicioActual);
    int filaTauler = figura.getFila() - 1;
    for (int filaPosicioActual = 0; filaPosicioActual < figura.getAlcada(); filaPosicioActual++)
    {
        int colTauler = figura.getColumna() + 1;
        for (int colPosicioActual = 0; colPosicioActual < figura.getLlargada(); colPosicioActual++)
        {
            if (posicioActual[filaPosicioActual][colPosicioActual] > 0)
            {
                m_tauler[filaTauler][colTauler] = color;
                m_casellesLliures[filaTauler]--;

                if (m_casellesLliures[filaTauler] == 0)
                {
                    filesColocades++;
                    eliminaFila(filaTauler);
                }
            }
            colTauler++;
        }
        filaTauler++;
    }
    return filesColocades;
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

void Tauler::getValorsTauler(ColorFigura tauler[MAX_FILA][MAX_COL])
{
    for (int i = 0; i < MAX_FILA; i++)
    {
        for (int j = 0; j < MAX_COL; j++)
        {
            tauler[i][j] = m_tauler[i][j + 2];
        }
    }
}