#ifndef TAULER_H
#define TAULER_H
#include "Figura.h"

#define MAX_FILES 8
#define MAX_COLUMNES 8

class Tauler
{
public:
	bool xocFigura(const Figura& figura); //la figura xoca o bé amb una cantonada del tauler o be amb una altre figura
	int colocaFigura(const Figura& figura); //coloca la figura a la seva posicio final
	void eliminaFila(int fila);	//elimina una fila després de que una figura hagi completat una fila

	Tauler();

private:
	int m_casellesLliures[MAX_FILES]; //guarda les caselles lliures
	ColorFigura m_tauler[MAX_FILES + 2][MAX_COLUMNES + 4]; //matriu que guarda el numeros amb el color que li pertany
};

#endif