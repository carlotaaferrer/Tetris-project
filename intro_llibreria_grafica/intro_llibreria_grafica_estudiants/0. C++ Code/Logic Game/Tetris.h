#ifndef TETRIS
#define TETRIS

#define SDL_MAIN_HANDLED

#include "Partida.h"
#include <list>
#include <windows.h>
#include "../Graphic Lib/libreria.h"

using namespace std;

typedef struct
{
	string nom;
	int punts;
} Punts;

class Tetris
{
public:
	Tetris(const string& fitxerPuntuacions);
	int jocPartida(Screen& pantalla, ModeJoc mode, const string& nomFitxerInicial, const string& nomFitxerFigures, const string& nomFitxerMoviments);
	void actualitzaPunts(const string& nom, int punts);
	void puntuacio();
	void llistaPunts(const string& nomFitxer);
private:
	Partida m_partida;
	list<Punts> m_punt;
};

#endif