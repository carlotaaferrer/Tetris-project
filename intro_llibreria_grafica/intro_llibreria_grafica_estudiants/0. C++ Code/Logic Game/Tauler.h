#ifndef TAULER_H
#define TAULER_H

#include "Figura.h"

const int MAX_FILA = 21;
const int MAX_COL = 11;

class Tauler
{
public:

    bool xocFigura(const Figura& figura);
    int colocaFigura(const Figura& figura);
    void inicialitzaTauler(ColorFigura tauler[MAX_FILA][MAX_COL]);
    void eliminaFila(int fila);
    void dibuixaFigura(const Figura& figura);
    void dibuixaTauler();

    void getValorsTauler(ColorFigura tauler[MAX_FILA][MAX_COL]);

    Tauler();

private:
    int m_casellesLliures[MAX_FILA];
    ColorFigura m_tauler[MAX_FILA + 2][MAX_COL + 4];

};
#endif