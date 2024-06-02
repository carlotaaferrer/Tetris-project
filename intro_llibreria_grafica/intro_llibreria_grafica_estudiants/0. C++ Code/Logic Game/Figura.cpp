#include "Figura.h"
#include "GraphicManager.h"

void Figura::dibuixaFigura()
{
	for (int i = 0; i < m_alcada; i++)
	{
		for (int j = 0; j < m_llargada; j++)
		{
			if (m_posicioActual[i][j] != 0)
			{
				int posX = POS_X_TAULER + (m_columna + j) * MIDA_QUADRAT;
				int posY = POS_Y_TAULER + (m_fila + i) * MIDA_QUADRAT;

				GraphicManager::getInstance()->drawSprite(IMAGE_NAME(m_color + 1), posX, posY, false);
			}
		}
	}
}

void Figura::dibuixBloc(ColorFigura color, int posX, int posY)
{
	IMAGE_NAME grafic;

	switch (color)
	{
	case COLOR_GROC:
		grafic = GRAFIC_QUADRAT_GROC;
		break;
	case COLOR_BLAUCEL:
		grafic = GRAFIC_QUADRAT_BLAUCEL;
		break;
	case COLOR_MAGENTA:
		grafic = GRAFIC_QUADRAT_MAGENTA;
		break;
	case COLOR_TARONJA:
		grafic = GRAFIC_QUADRAT_TARONJA;
		break;
	case COLOR_BLAUFOSC:
		grafic = GRAFIC_QUADRAT_BLAUFOSC;
		break;
	case COLOR_VERMELL:
		grafic = GRAFIC_QUADRAT_VERMELL;
		break;
	case COLOR_VERD:
		grafic = GRAFIC_QUADRAT_VERD;
		break;
	}

	GraphicManager::getInstance()->drawSprite(grafic, posX, posY, false);
}

void Figura::recuperaForma()
{
	for (int i = 0; i < m_alcada; i++)
	{
		for (int j = 0; j < m_llargada; j++)
		{
			m_posicioActual[i][j] = 0;
		}
	}
}

void Figura::getPosicioActual(int posicioActual[MAX_ALCADA][MAX_AMPLADA]) const
{
	for (int i = 0; i < m_alcada; i++)
	{
		for (int j = 0; j < m_llargada; j++)
		{
			posicioActual[i][j] = m_posicioActual[i][j];
		}
	}

}

void Figura::inicialitzaForma(TipusFigura tipus)
{
	switch (tipus)
	{
	case FIGURA_O:
		m_llargada = 2;
		m_alcada = 2;
		m_posicioActual[0][0] = 1;
		m_posicioActual[0][1] = 1;
		m_posicioActual[1][0] = 1;
		m_posicioActual[1][1] = 1;
		m_color = COLOR_GROC;
		break;
	case FIGURA_I:
		m_llargada = 4;
		m_alcada = 4;
		recuperaForma(); //inicialitza la matriu amb 0 abans d'asignar nous valors
		m_posicioActual[1][0] = 1;
		m_posicioActual[1][1] = 1;
		m_posicioActual[1][2] = 1;
		m_posicioActual[1][3] = 1;
		m_color = COLOR_BLAUCEL;
		break;
	case FIGURA_T:
		m_llargada = 3;
		m_alcada = 3;
		recuperaForma();
		m_posicioActual[0][1] = 1;
		m_posicioActual[1][0] = 1;
		m_posicioActual[1][1] = 1;
		m_posicioActual[1][2] = 1;
		m_color = COLOR_MAGENTA;
		break;
	case FIGURA_L:
		m_llargada = 3;
		m_alcada = 3;
		recuperaForma();
		m_posicioActual[0][2] = 1;
		m_posicioActual[1][0] = 1;
		m_posicioActual[1][1] = 1;
		m_posicioActual[1][2] = 1;
		m_color = COLOR_TARONJA;
		break;
	case FIGURA_J:
		m_llargada = 3;
		m_alcada = 3;
		recuperaForma();
		m_posicioActual[0][0] = 1;
		m_posicioActual[1][0] = 1;
		m_posicioActual[1][1] = 1;
		m_posicioActual[1][2] = 1;
		m_color = COLOR_BLAUFOSC;
		break;
	case FIGURA_Z:
		m_llargada = 3;
		m_alcada = 3;
		recuperaForma();
		m_posicioActual[0][0] = 1;
		m_posicioActual[0][1] = 1;
		m_posicioActual[1][1] = 1;
		m_posicioActual[1][2] = 1;
		m_color = COLOR_VERMELL;
		break;
	case FIGURA_S:
		m_llargada = 3;
		m_alcada = 3;
		recuperaForma();
		m_posicioActual[0][1] = 1;
		m_posicioActual[0][2] = 1;
		m_posicioActual[1][0] = 1;
		m_posicioActual[1][1] = 1;
		m_color = COLOR_VERD;
		break;
	}

}

void Figura::inicialitzaFigura(TipusFigura tipus, int fila, int columna)
{
	m_tipus = tipus;
	m_gir = 0;
	m_fila = fila;
	m_columna = columna;
	inicialitzaForma(tipus);
}

void Figura::desplacamentLateral(int desplacament)
{
	m_columna += desplacament;
}

void Figura::desplacamentAbaix()
{
	m_fila += 1;
}

void Figura::pujar()
{
	m_fila -= 1;
}

void Figura::girar(DireccioGir direccio) //transposar matriu + invertir files o invertir columnes
{
	transposarMatriu();

	if (direccio == GIR_HORARI)
	{
		invertirColumnes();
		if (m_gir == 3)
		{
			m_gir = 0;
		}
		else
		{
			m_gir++;
		}
	}

	else
	{
		invertirFiles();
		if (m_gir == 0)
			m_gir = 3;
		else
			m_gir--;
	}
}


void Figura::transposarMatriu()
{
	int trasposada;

	for (int i = 1; i < m_alcada; i++)
	{
		for (int j = 0; j < i; j++)
		{
			trasposada = m_posicioActual[i][j];
			m_posicioActual[i][j] = m_posicioActual[j][i];
			m_posicioActual[j][i] = trasposada;
		}
	}
}

void Figura::invertirColumnes()
{
	int firstColumn, secndColumn, invertida;

	if (m_llargada != 2) //nomes el quadrat, no cal invertir
	{
		if (m_llargada == 3)
		{
			firstColumn = 0;
			secndColumn = 2;
		}
		else // llargada=4
		{
			firstColumn = 1;
			secndColumn = 2;
		}

		for (int i = 0; i < m_alcada; i++) //canvi de columnes corresponents
		{
			invertida = m_posicioActual[i][firstColumn];
			m_posicioActual[i][firstColumn] = m_posicioActual[i][secndColumn];
			m_posicioActual[i][secndColumn] = invertida;
		}
	}
}

void Figura::invertirFiles()
{
	int primera, segona, invertida;

	if (m_alcada != 2) //quadrat
	{
		if (m_alcada == 3)
		{
			primera = 0;
			segona = 2;
		}
		else // alcada=4
		{
			primera = 1;
			segona = 2;
		}

		for (int i = 0; i < m_llargada; i++) //canvi de files corresponents
		{
			invertida = m_posicioActual[primera][i];
			m_posicioActual[primera][i] = m_posicioActual[segona][i];
			m_posicioActual[segona][i] = invertida;
		}
	}
}