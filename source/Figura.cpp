#include Figura.h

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
		case FIGURA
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

void Figura::getPosicioActual(int posicio[MAX_ALCADA][MAX_LLARGADA])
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

void Figura::girar(DireccioGir direccio)
{
	transposarMatriu();

	if (direccio == GIR_HORARI)
	{
		invertirMatriuDreta();
	}

	else
	{
		invertirMatriuEsquerra();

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