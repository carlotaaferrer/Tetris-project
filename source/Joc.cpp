#include "Joc.h"
#include <fstream>
#include <iostream>

using namespace std;

void inicialitza(const string& nomFitxer)
{
	ifstream Fitxer;
	Fitxer.open(nomFitxer);
	int tipus, fila, columna, gir;
	ColorFigura taulerInicial[MAX_FILES][MAX_COLUMNES];

	if (Fitxer.is_open())
	{
		fitxer >> tipus >> fila >> columna >> gir;
		m_figuraBaixant.inicialitza(TipusFigura(tipus), fila, columna);
		for (int i = 0; i < gir; i++)
		{
			m_figuraBaixant.girar(DireccioGir GIR_HORARI);

		}
		//no entec com inicialitzar el color. Per on t'el pasen??
		m_tauler.inicialitza(taulerInicial);
		Fitxer.close();
	}
}

bool giraFigura(DireccioGir direccio) //el parametre direccio ha de ser un valor del 0 al 3
{

}

bool mouFigura(int dirX)
{

}

int baixaFigura()
{

}

void escriuTauler(const string& nomFitxer)
{

}