#ifndef TAULER_H
#define TAULER_H
#include "Figura.h"

const int MAX_FILA = 21;
const int MAX_COL = 11;

class Tauler
{
public:
	bool xocFigura(const Figura& figura); //la figura xoca o bé amb una cantonada del tauler o be amb una altre figura
	int colocaFigura(const Figura& figura); //coloca la figura a la seva posicio final
	void inicialitzaTauler(ColorFigura tauler[MAX_FILA][MAX_COL]);
	void dibuixaTauler();
	void dibuixaFigura(const Figura& figura);

	void getValorsTauler(ColorFigura tauler[MAX_FILA][MAX_COL]);

	Tauler();

private:
	int m_casellesLliures[MAX_FILA]; //guarda les caselles lliures
	ColorFigura m_tauler[MAX_FILA + 2][MAX_COL + 4]; //matriu que guarda el numeros amb el color que li pertany

	void eliminaFila(int fila);	//elimina una fila després de que una figura hagi completat una fila

};

#endif