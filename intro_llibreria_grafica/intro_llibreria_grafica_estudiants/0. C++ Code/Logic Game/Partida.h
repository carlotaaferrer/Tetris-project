#ifndef PARTIDA
#define PARTIDA

#include "Joc.h"
#include "InfoJoc.h"
#include "LlistaFigura.h"
#include "LlistaMoviment.h"
#include <ctime>

const int puntsSeguentNivell = 1000;
const int augmentVelocitatNivell = 0.75;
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
	Partida(ModeJoc mode) : m_mode(mode), m_temps(0.0), m_puntuacio(0), m_nivell(1), m_vel(1), m_partidaPerdida(false)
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
	bool getPartidaPerduda() const { return m_partidaPerdida; }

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