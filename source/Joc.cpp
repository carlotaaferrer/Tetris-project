#include "Joc.h"
#include <fstream>
#include <iostream>

using namespace std;

void Joc::inicialitza(const string& nomFitxer)
{
	ifstream Fitxer;
	Fitxer.open(nomFitxer);
	int tipus, fila, columna, gir, color;
	ColorFigura taulerInicial[MAX_FILES][MAX_COLUMNES];

	if (Fitxer.is_open())
	{
		fitxer >> tipus >> fila >> columna >> gir;
		m_figuraBaixant.inicialitza(TipusFigura(tipus), fila, columna);
		
		for (int i = 0; i < gir; i++)
		{
			m_figuraBaixant.girar(GIR_HORARI);
		}
		
		for (int i = 0; i < MAX_FILES; i++)
		{
			for (int j = 0; j < MAX_COLUMNES; j++)
			{
				fitxer >> color;
				taulerInicial[i][j] = ColorFigura(color); //assigna a les posicions del tauler el numero que pertany al color de la figura
			}
		}
		
		m_tauler.inicialitza(taulerInicial);
		Fitxer.close();
	}
}

bool Joc::giraFigura(DireccioGir direccio) //el parametre direccio ha de ser un valor del 0 al 3
{
	m_figuraBaixant.girar(direccio);
	bool xoquen = m_tauler.xocFigura(m_figuraBaixant);

	if (xoquen = true)
	{
		if (direccio = GIR_HORARI)
		{
			direccio = GIR_ANTI_HORARI;
		}
		else
		{
			direccio = GIR_HORARI;
		}
		m_figuraBaixant.girar(direccio);
	}
	return !xoquen; //sempre retornem que no xoquen perque l'objectiu d'aquesta funcio es arreglar el xoc entre dues figures perque no passi
}	

bool Joc::mouFigura(int desplacament)
{
	m_figuraBaixant.desplacamentLateral(desplacament);
	bool xoquen = m_tauler.xocFigura(m_figuraBaixant);

	if (xoquen = true)
	{
		m_figuraBaixant.desplacamentLateral(-desplacament);
	}

	return !xoquen; //retorna sempre !xoquen ja que l'objectiu de la funcio es arreglar un joc si al moure xoquen
}

int Joc::baixaFigura()
{
	int nFiles = 0;
	m_figuraBaixant.desplacamentAbaix();

	if (m_tauler.xocFigura(m_figuraBaixant))
	{
		m_figuraBaixant.pujar();
		nFiles = m_tauler.colocaFigura(m_figuraBaixant);
		//inicialitzar figura?

	}
	return nFiles;

}

void Joc::escriuTauler(const string& nomFitxer)
{
	ofstream fitxer;
	fitxer.open(nomfitxer);

	if (fitxer.is_open())
	{
		//falta

		for (int i = 0; i < MAX_FILES; i++)
		{
			for (int j = 0; j < MAX_COLUMNES; j++)
			{
				fitxer << m_tauler[i][j] << " ";

			}
			fitxer << endl;
		}
		fitxer.close();
	}


}