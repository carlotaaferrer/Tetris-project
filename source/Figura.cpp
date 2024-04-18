#include Figura.h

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

void Figura::recuperaFormaActual()
{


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