#include "Tauler.h"
#include <iostream>

using namespace std;

bool Tauler::xocFigura(const Figura& figura)
{
    bool xocFigura = false;
    int mascara[MAX_ALCADA][MAX_AMPLADA];

    int filaPosicioActual = 0;
    int filaTauler = figura.getFila() - 1;
    figura.getMascara(mascara);
    do
    {
        int colPosicioActual = 0;
        int colTauler = figura.getColumna() + 1;
        do
        {
            if ((posicioActual[filaPosicioActual][colPosicioActual] * m_tauler[filaTauler][colTauler]) != 0)
            {
                xocFigura = true;
            }
            colposicioActual++;
            colTauler++;
        } while ((!xocFigura) && (colPosicioActual < figura.getLlargada()));

        filaPosicioActual++;
        filaTauler++;
    } while ((!xocFigura) && (filaPosicioActual < figura.getAlcada()));

    return xocFigura;
}

int Tauler::colocaFigura(const Figura& figura)
{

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