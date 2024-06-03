#ifndef FIGURA_H
#define FIGURA_H

#include "InfoJoc.h"

const int N_TIPUSFIGURES = 7;
const int MAX_AMPLADA = 4;
const int MAX_ALCADA = 4;



typedef enum
{
	NO_FIGURA = 0,
	FIGURA_O,
	FIGURA_I,
	FIGURA_T,
	FIGURA_L,
	FIGURA_J,
	FIGURA_Z,
	FIGURA_S
}TipusFigura;

typedef struct
{
	TipusFigura tipusFigura;
	int fila;
	int columna;
	int gir;
} InfoFigura;

typedef enum
{
	COLOR_NEGRE = 0,
	COLOR_GROC,
	COLOR_BLAUCEL,
	COLOR_MAGENTA,
	COLOR_TARONJA,
	COLOR_BLAUFOSC,
	COLOR_VERMELL,
	COLOR_VERD,
	NO_COLOR
} ColorFigura;

typedef enum
{
	GIR_HORARI = 0,
	GIR_ANTI_HORARI
} DireccioGir;

class Figura
{
public:
	Figura() : m_tipus(NO_FIGURA), m_color(NO_COLOR), m_llargada(0), m_alcada(0), m_fila(0), m_columna(0), m_gir(0) {}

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

	void inicialitzaFigura(TipusFigura tipus, int fila, int columna);
	void desplacamentLateral(int desplacament);
	void desplacamentAbaix();
	void girar(DireccioGir direccio);
	void pujar();
	void dibuixBloc(ColorFigura color, int posX, int posY);
	void dibuixaFigura();

	TipusFigura getTipus() const { return m_tipus; }
	ColorFigura getColor() const { return m_color; }
	int getLlargada() const { return m_llargada; }
	int getAlcada() const { return m_alcada; }
	int getFila() const { return m_fila; }
	int getColumna() const { return m_columna; }
	void getPosicioActual(int posicioActual[MAX_ALCADA][MAX_AMPLADA]) const;

private:
	TipusFigura m_tipus;
	ColorFigura m_color;
	int m_posicioActual[MAX_ALCADA][MAX_AMPLADA]; //matriu 4*4 que ens diu la posicio de la nostre figura
	int m_llargada;
	int m_alcada;
	int m_fila;
	int m_columna;
	int m_gir; //pot contenir un num de 0 a 3 i ens indica els girs que ha fet la figura

	void recuperaForma();
	void inicialitzaForma(TipusFigura tipus);
	void transposarMatriu();
	void invertirColumnes();
	void invertirFiles();
};

#endif