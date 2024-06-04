#ifndef PARTIDA
#define PARTIDA

#include "Joc.h"
#include "InfoJoc.h"
#include "LlistaFigura.h"
#include "LlistaMoviment.h"
#include <ctime>

const int PUNTS_FIGURA = 10;
const int PUNTS_FILA = 100;
const int DOBLE_FILA = 50;
const int TRIPLE_FILA = 75;
const int QUADRUPLE_FILA = 100;

const int CANVI_NIVELL = 200;
const double VELOCITAT_INICIAL = 1.0;
const double CANVI_VELOCITAT = 0.75;

const int puntsSeguentNivell;
const int puntuacio[5] = { 10, 100, 150, 175, 200 };

typedef enum
{
	MODE_NORMAL,
	MODE_TEST
} ModeJoc;

class Partida
{
public:
	Partida();
	Partida(ModeJoc mode) : m_mode(mode), m_temps(0.0), m_puntuacio(0), m_nivell(1), m_vel(VELOCITAT_INICIAL), m_partidaPerdida(false)
	{
		srand(time(0));
	}

	void inicialitzaPartida(const string& nomFitxerInicial, const string& nomFitxerFigures, const string& nomFitxerMoviments);
	void actualitza(double deltaTime);

	void actualitzaPunts(int nFilesEliminades);
	void actualitzaPartida(double deltaTime);
	void actualitzaProva(double deltaTime);
	void inicialitzaFiguresProva(const string& nomFitxer);
	void inicialitzaMovimentsProva(const string& nomFitxer);

	int getPuntuacio() const { return m_puntuacio; }

private:
	Joc m_joc;
	ModeJoc m_mode;
	double m_temps;
	int m_puntuacio;
	int m_nivell;
	LlistaFigura m_figura;
	LlistaMoviment m_moviment;
	double m_vel;
	bool m_partidaPerdida;




};
#endif