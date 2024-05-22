#ifndef TETRIS.H
#define TETRIS.H

#include "Partida.h"

class Tetris
{
public:
	void mostraPuntuacions(int puntuacions[]);
	void juga();
private:
	Partida m_joc;
	int puntuacions[]; //Els valors en aquesta llista han d’estar sempre en ordre descendent de puntuació

};


#endif