#include "Tetris.h"
#include <fstream>
#include <iostream>
using namespace std;

//Definicio necesaria per poder incloure la llibreria i que trobi el main
//#define SDL_MAIN_HANDLED
#include <windows.h>
//Llibreria grafica
#include "../Graphic Lib/libreria.h"
#include "../Graphic Lib/NFont/NFont.h"



Tetris::Tetris(const string& fitxerPuntuacions)
{
    ifstream fitxer;
    Punts punt;
    fitxer.open(fitxerPuntuacions);

    if (fitxer.is_open())
    {
        fitxer >> punt.nom >> punt.punts;

        while (!fitxer.eof())
        {
            m_punt.push_back(punt);
            fitxer >> punt.nom >> punt.punts;
        }

        fitxer.close();
    }
}

void Tetris::puntuacio()
{
    int i = 1;
    list<Punts>::iterator iterador = m_punt.begin();

    cout << endl;
    cout <<"    .______    __    __  .__   __. .___________. __    __       ___        ______  __    ______   .__   __.      _______." << endl;
    cout <<"    |   _  /  |  |  |  | |  / |  | |           ||  |  |  |     /   /      /      ||  |  /  __  /  |  / |  |     /       |" << endl;
    cout <<"    |  |_)  | |  |  |  | |   /|  | `---|  |----`|  |  |  |    /  ^  /    |  ,----'|  | |  |  |  | |   /|  |    |   (----`" << endl;
    cout <<"    |   ___/  |  |  |  | |  . `  |     |  |     |  |  |  |   /  /_/  /   |  |     |  | |  |  |  | |  . `  |     /   /    " << endl;
    cout <<"    |  |      |  `--'  | |  |/   |     |  |     |  `--'  |  /  _____  /  |  `----.|  | |  `--'  | |  |/   | .----)   |   " << endl;
    cout <<"    | _|       /______/  |__| /__|     |__|      /______/  /__/     /__/  /______||__|  /______/  |__| /__| |_______/    " << endl;
    cout << endl;
    cout <<"    ---------------------------------------------------------------------------------------------------------------------" << endl;

    while (iterador != m_punt.end())
    {
        cout << i << ". " << iterador->nom << " " << iterador->punts << endl;
        i++;
        iterador++;
    }
    cout << endl;

}

int Tetris::jocPartida(Screen& pantalla, ModeJoc mode, const string& nomFitxerInicial, const string& nomFitxerFigures, const string& nomFitxerMoviments)
{
    pantalla.show();

    Partida game(mode);
    game.inicialitzaPartida(nomFitxerInicial, nomFitxerFigures, nomFitxerMoviments);

    PlaySound(TEXT("./data/Audio/tetris-theme-korobeiniki-rearranged-arr-for-strings-185592.wav"), NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);

    Uint64 i = SDL_GetPerformanceCounter();
    Uint64 j = 0;
    double deltaTime = 0;

    while (!Keyboard_GetKeyTrg(KEYBOARD_ESCAPE) && !game.getPartidaPerduda())
    {
        j = i;
        i = SDL_GetPerformanceCounter();
        deltaTime = (double)((i - j) / (double)SDL_GetPerformanceFrequency());
        pantalla.processEvents();
        game.actualitza(deltaTime);
        pantalla.update();
    }

    PlaySound(NULL, 0, 0);

    int punts = game.getPuntuacio();

    return punts;
}

void Tetris::actualitzaPunts(const string& nom, int punts)
{
    list<Punts>::iterator iterador = m_punt.begin();
    bool puntTrobat = false;
    Punts punt;

    while (!puntTrobat && (iterador != m_punt.end()))
    {
        if (iterador->punts > punts)
        {
            puntTrobat = true;
        }
        else
        {
            iterador++;
        }
    }

    punt.nom = nom;
    punt.punts = punts;
    m_punt.insert(iterador, punt);
}

void Tetris::llistaPunts(const string& nomFitxer)
{
    ofstream fitxer;
    fitxer.open(nomFitxer);
    list<Punts>::iterator iterador = m_punt.begin();

    while (iterador != m_punt.end())
    {
        fitxer << iterador->nom << " " << iterador->punts << endl;
        iterador++;
    }

    fitxer.close();
}