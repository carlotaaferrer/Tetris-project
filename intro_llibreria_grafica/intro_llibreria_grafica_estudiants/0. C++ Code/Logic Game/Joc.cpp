#include "Joc.h"
#include <fstream>
using namespace std;

void Joc::dibuixaPartida()
{
	m_tauler.dibuixaTauler();
	m_figuraBaixant.dibuixaFigura();
}

bool Joc::apareixFigura()
{
	srand(rand() ^ time(NULL));
	int figuraRandom = (rand() % N_TIPUS_FIGURES) + 1; // Generar un tipus de figura aleatori
	int gir = rand() % 3;
	int posX = 1; // Posicionar la figura a la part superior (fila)
	int posY = MAX_COL / 2; // Posicionar la figura al centre horitzontal (columnes)
	m_figuraBaixant.inicialitzaFigura(TipusFigura(figuraRandom), posX, posY);

	bool xocFigura = m_tauler.xocFigura(m_figuraBaixant);
	return xocFigura;
}

void Joc::crearFigura(InfoFigura Tipusfigura)
{
	m_figuraBaixant.inicialitzaFigura(Tipusfigura.tipus, Tipusfigura.fila, Tipusfigura.columna);

	for (int i = 0; i < Tipusfigura.gir; i++)
	{
		m_figuraBaixant.giraFigura(GIR_HORARI);
	}
}

void Joc::inicialitzaPartida(const string& nomFitxer)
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
			m_figuraBaixant.giraFigura(GIR_HORARI);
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

bool Joc::girarFigura(DireccioGir direccio)
{
	m_figuraBaixant.giraFigura(direccio);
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
		m_figuraBaixant.giraFigura(direccio);
	}
	return !xoquen; //sempre retornem que no xoquen perque l'objectiu d'aquesta funcio es arreglar el xoc entre dues figures perque no passi
}

int Joc::baixarFigura()
{
	int nFiles = -1;
	m_figuraBaixant.desplacamentVertical();

	if (m_tauler.xocFigura(m_figuraBaixant))
	{
		m_figuraBaixant.pujaFigura();
		nFiles = m_tauler.colocaFigura(m_figuraBaixant);
		m_figuraBaixant.inicialitzaFigura(NO_FIGURA, -1, -1);
	}
	return nFiles;
}

bool Joc::desplacamentFigura(int desplacament)
{
	m_figuraBaixant.desplacamentLateral(desplacament);
	bool xoquen = m_tauler.xocFigura(m_figuraBaixant);

	if (xoquen == true)
	{
		m_figuraBaixant.desplacamentLateral(-desplacament);
	}

	return !xoquen; //retorna sempre !xoquen ja que l'objectiu de la funcio es arreglar un joc si al moure xoquen
}



int Joc::colocarFigura()
{
	int files;
	do
	{
		files = baixarFigura();
	} while (files == -1);
	return files;
}

void Joc::escriuTauler(const string& nomFitxer)
{
	ColorFigura tauler[MAX_FILA][MAX_COL];

	ofstream fitxer;
	fitxer.open(nomFitxer);

	if (fitxer.is_open())
	{
		if (m_figuraBaixant.getTipus() != NO_FIGURA)
		{
			m_tauler.colocaFigura(m_figuraBaixant);
		}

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

