#ifndef JOC_H
#define JOC_H

#include "Tauler.h"
#include "Figura.h"
#include <string>

using namespace std;

class Joc
{
public:

	Tauler getTauler() const { return m_tauler; }
	Figura getFiguraBaixant() const { return m_figuraBaixant; }
	int getPuntuacio() const { return m_puntuacio; }
	int getNivell() const { return m_nivell; }

	void inicialitza(const string& nomFitxer);
	bool giraFigura(DireccioGir direccio);
	bool mouFigura(int desplacament);
	int baixaFigura();
	void escriuTauler(const string& nomFitxer);
	void dibuixaPartida();
	bool apareixFigura();
	void novaFigura(InfoFigura figura);
	int colocaFigura();

	Joc() : m_puntuacio(0), m_nivell(0) {}

private:
	Tauler m_tauler;
	Figura m_figuraBaixant;
	int m_puntuacio;
	int m_nivell;

};

#endif