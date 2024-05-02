#include "Figura.h"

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
		recuperaForma();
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
	m_fila = fila;
	m_columna = columna;
	m_gir = 0;
	inicialitzaForma(tipus);
}

void Figura::getPosicioActual(int posicio[MAX_ALCADA][MAX_LLARGADA]) const
{
	for (int i = 0; i < MAX_ALCADA; i++)
	{
		for (int j = 0; j < MAX_LLARGADA; i++)
		{
			posicio[i][j] = m_posicioActual[i][j];
		}
	}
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

void Figura::girar(DireccioGir direccio)
{
	transposarMatriu();

	if (direccio == GIR_HORARI)
	{
		invertirColumnes();
		m_gir = (m_gir + 1) % 4; //m_gir ha de tenir valor entre 0 i 3
	}

	else
	{
		invertirFiles();
		m_gir = (m_gir - 1) % 4; //m_gir - 1 perque es gir antihorari
	}
}


void Figura::transposarMatriu()
{
	int aux;

	for (int i = 1; i < m_alcada; i++)
	{
		for (int j = 0; j < i; j++)
		{
			aux = m_posicioActual[i][j];
			m_posicioActual[i][j] = m_posicioActual[j][i];
			m_posicioActual[j][i] = aux;
		}
	}
}

void Figura::invertirColumnes()
{
	int columna1, columna2;
	int aux;

	if (m_llargada != 2) //nomes el quadrat, no cal invertir
	{
		if (m_llargada == 3)
		{
			columna1 = 0;
			columna2 = 2;

		}
		else // llargada=4
		{
			columna1 = 1;
			columna2 = 2;
		}
		
		for (int i = 0; i < m_alcada; i++) //canvi de columnes corresponents
		{
			aux = m_posicioActual[i][columna1];
			m_posicioActual[i][columna1] = m_posicioActual[i][columna2];
			m_posicioActual[i][columna2] = aux;
		}
	}
}

void Figura::invertirFiles()
{
	int fila1, fila2;
	int aux;

	if (m_alcada != 2) //quadrat
	{
		if (m_alcada == 3)
		{
			fila1 = 0;
			fila2 = 2;
		}
		else // alcada=4
		{
			fila1 = 1;
			fila2 = 2;
		}
		
		for (int i = 0; i < m_llargada; i++) //canvi de files corresponents
		{
			aux = m_posicioActual[fila1][i];
			m_posicioActual[fila1][i] = m_posicioActual[fila2][i];
			m_posicioActual[fila2][i] = aux;
		}

	}


}