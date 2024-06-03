#include "Joc.h"
#include "Figura.h"
#include <fstream>
#include <iostream>

using namespace std;

bool Joc::apareixFigura()
{
	TipusFigura tipusFigura = TipusFigura((rand() % N_TIPUS_FIGURES) + 1);
	int colMaxima = N_COL_TAULER - 2;
	int columna = (rand() % colMaxima) + 1;
	int nGir = (rand() % 4);

	if (tipusFigura == FIGURA_O)
	{
		colMaxima = N_COL_TAULER - 1;
	}
	else
	{
		if (tipusFigura == FIGURA_I)
		{
			colMaxima = N_COL_TAULER - 3;
		}

	}

	m_figuraBaixant.inicialitzaFigura(tipusFigura, 1, columna);

	for (int i = 0; i < nGir; i++)
	{
		m_figuraBaixant.girar(GIR_HORARI);
	}

	bool colisiona = m_tauler.xocFigura(m_figuraBaixant);
	return colisiona;
}

void Joc::novaFigura(InfoFigura figura)
{
	m_figuraBaixant.inicialitzaFigura(figura.tipusFigura, figura.fila, figura.columna);

	for (int i = 0; i < figura.gir; i++)
	{
		m_figuraBaixant.girar(GIR_HORARI);
	}
}

void Joc::dibuixaPartida()
{
	m_tauler.dibuixaTauler();
	m_figuraBaixant.dibuixaFigura();
}

void Joc::inicialitza(const string& nomFitxer)
{
	ifstream Fitxer;
	Fitxer.open(nomFitxer);
	int tipus, fila, columna, gir, color;
	ColorFigura taulerInicial[MAX_FILA][MAX_COL];

	if (Fitxer.is_open())
	{
		Fitxer >> tipus >> fila >> columna >> gir;
		m_figuraBaixant.inicialitzaFigura(TipusFigura(tipus), fila, columna);

		for (int i = 0; i < gir; i++)
		{
			m_figuraBaixant.girar(GIR_HORARI);
		}

		for (int i = 0; i < MAX_FILA; i++)
		{
			for (int j = 0; j < MAX_COL; j++)
			{
				Fitxer >> color;
				taulerInicial[i][j] = ColorFigura(color); //assigna a les posicions del tauler el numero que pertany al color de la figura
			}
		}

		m_tauler.inicialitzaTauler(taulerInicial);
		Fitxer.close();
	}
}

bool Joc::giraFigura(DireccioGir direccio)
{
	m_figuraBaixant.girar(direccio);
	bool xoquen = m_tauler.xocFigura(m_figuraBaixant);

	if (xoquen == true)
	{
		if (direccio == GIR_HORARI)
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

	if (xoquen == true)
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
		m_figuraBaixant.inicialitzaFigura(NO_FIGURA, -1, -1);
	}
	return nFiles;
}

void Joc::escriuTauler(const string& nomFitxer)
{
	ofstream fitxer;
	fitxer.open(nomFitxer);
	if (fitxer.is_open())
	{
		if (m_figuraBaixant.getTipus() != NO_FIGURA)
		{
			m_tauler.colocaFigura(m_figuraBaixant);
		}

		ColorFigura tauler[MAX_FILA][MAX_COL];
		m_tauler.getValorsTauler(tauler);

		for (int i = 0; i < MAX_FILA; i++)
		{
			for (int j = 0; j < MAX_COL; j++)
			{
				fitxer << int(tauler[i][j]) << " ";
			}
			fitxer << endl;
		}
		fitxer.close();
	}
}

int Joc::colocaFigura()
{
	int files = 0;

	while(files == -1)
	{
		files = baixaFigura();
	}

	return files;
}