#ifndef FIGURA_H
#define FIGURA_H

#include "InfoJoc.h"

const int MAX_ALCADA = 4;
const int MAX_AMPLADA = 4;

class Figura
{
public:

    Figura() : m_tipus(NO_FIGURA), m_color(NO_COLOR), m_llargada(0), m_alcada(0), m_fila(0), m_columna(0), m_gir(0) { recuperaForma(); }

    Figura(TipusFigura tipus, ColorFigura color, int llargada, int alcada, int fila, int columna, int gir) :
        m_tipus(tipus), m_color(color), m_llargada(llargada), m_alcada(alcada), m_fila(fila), m_columna(columna), m_gir(gir)
    {
        for (int i = 0; i < MAX_ALCADA; i++)
        {
            for (int j = 0; j < MAX_AMPLADA; j++)     //inicialitza la matriu de la figura a 0 en totes les posicions (4*4)
            {
                m_posicioActual[i][j] = 0;
            }
        }
    }

    void trasposarPosicioActual();
    void invertirFiles();
    void invertirColumnes();
    void inicialitzaFigura(TipusFigura tipus, int fila, int columna);
    void giraFigura(DireccioGir direccio);
    void desplacamentVertical();
    void pujaFigura();
    void dibuixaFigura();
    void desplacamentLateral(int desplacament);
    void recuperaForma();
    void inicialitzaForma(TipusFigura tipus);
 
    int getAlcada() const { return m_alcada; }
    int getFila() const { return m_fila; }
    void getPosicioActual(int posicioActual[MAX_ALCADA][MAX_AMPLADA]) const;
    TipusFigura getTipus() const { return m_tipus; }
    int getColumna() const { return m_columna; }
    ColorFigura getColor() const { return m_color; }
    int getLlargada() const { return m_llargada; }

private:
    TipusFigura m_tipus;
    int m_llargada;
    int m_posicioActual[MAX_ALCADA][MAX_AMPLADA];  //matriu 4*4 que ens diu la posicio de la nostre figura
    int m_fila;
    int m_alcada;
    int m_columna;
    ColorFigura m_color;
    int m_gir;  //pot contenir un num de 0 a 3 i ens indica els girs que ha fet la figura

};


#endif