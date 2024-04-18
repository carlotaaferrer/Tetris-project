#ifndef Tauler.h
#define Tauler.h

#define MAX_FILES 8
#define MAX_COLUMNES 8

class Tauler
{
public:
	bool xocFigura(const Figura& figura); //la figura xoca o bé amb una cantonada del tauler o be amb una altre figura
	int colocaFigura(const Figura& figura); //coloca la figura a la seva posicio final
	void eliminaFila(int fila);	//elimina una fila després de que una figura hagi completat una fila

	Tauler();

private:
	int m_casellesLliures[MAX_FILES][MAX_COLUMNES]; //guarda les caselles lliures
	ColorFigura m_tauler[MAX_FILES + 1][MAX_COLUMNES + 2]; //matriu que guarda el numeros amb el color que li pertany
};

Tauler::Tauler()
{

	for (int i = 0; i < MAX_FILES; i++)
	{
		m_tauler[i][0] = NO_COLOR;
		m_tauler[i][MAX_COL + 1] = NO_COLOR;
		m_tauler[MAX_FILES + 1][i] = NO_COLOR;
	}
	for (int i = 0, i < MAX_FILES; i++)
	{
		for (intj = 0; i < MAX_COLUMNES; i++)
		{
			m_casellesLliures[i][j] = 0;
		}
	}
}


#endif