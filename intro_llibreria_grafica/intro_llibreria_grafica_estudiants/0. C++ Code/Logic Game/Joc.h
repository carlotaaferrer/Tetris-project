#ifndef JOC_H
#define JOC_H

#include "Tauler.h"
#include "Figura.h"
#include <string>

using namespace std;

class Joc
{
public:

	bool apareixFigura();
	bool desplacamentFigura(int desplacament);
	int baixarFigura();
	void inicialitzaPartida(const string& nomFitxer);
	int colocarFigura();
	void crearFigura(InfoFigura Tipusfigura);
	bool girarFigura(DireccioGir direccio);
	void escriuTauler(const string& nomFitxer);
	void dibuixaPartida();

	Tauler getTauler() const { return m_tauler; }
	Figura getFiguraBaixant() const { return m_figuraBaixant; }
	int getPuntuacio() const { return m_puntuacio; }
	int getNivell() const { return m_nivell; }

	Joc(): m_puntuacio(0), m_nivell(0) {}

private:
	Tauler m_tauler;
	Figura m_figuraBaixant;
	int m_puntuacio;
	int m_nivell;
	Figura m_nextFigura;
};

#endif