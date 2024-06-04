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
    fitxer.open(fitxerPuntuacions);
    if (fitxer.is_open())
    {
        Punts p;
        fitxer >> p.nom >> p.punts;
        while (!fitxer.eof())
        {
            m_punt.push_back(p);
            fitxer >> p.nom >> p.punts;
        }
        fitxer.close();
    }
}

void Tetris::puntuacio()
{
    list<Punts>::iterator it = m_punt.begin();
    int ordre = 1;
    cout << endl;
    cout << "LLISTAT DE PUNTUACIONS" << endl;
    cout << "======================" << endl;
    while (it != m_punt.end())
    {
        cout << ordre << ". " << it->nom << " " << it->punts << endl;
        ordre++;
        it++;
    }
    cout << endl;
}

void Tetris::llistaPunts(const string& nomFitxer)
{
    ofstream fitxer;
    fitxer.open(nomFitxer);
    list<Punts>::iterator it = m_punt.begin();
    while (it != m_punt.end())
    {
        fitxer << it->nom << " " << it->punts << endl;
        it++;
    }
    fitxer.close();
}


void Tetris::actualitzaPunts(const string& nom, int punts)
{
    list<Punts>::iterator it = m_punt.begin();
    bool trobat = false;
    while (!trobat && (it != m_punt.end()))
    {
        if (it->punts > punts)
            trobat = true;
        else
            it++;
    }
    Punts p;
    p.nom = nom;
    p.punts = punts;
    m_punt.insert(it, p);
}

int Tetris::jocPartida(Screen& pantalla, ModeJoc mode, const string& nomFitxerInicial, const string& nomFitxerFigures, const string& nomFitxerMoviments)
{
    //Mostrem la finestra grafica
    pantalla.show();

    Partida game(mode);
    game.inicialitzaPartida(nomFitxerInicial, nomFitxerFigures, nomFitxerMoviments);

    Uint64 NOW = SDL_GetPerformanceCounter();
    Uint64 LAST = 0;
    double deltaTime = 0;

    do
    {
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();
        deltaTime = (double)((NOW - LAST) / (double)SDL_GetPerformanceFrequency());

        // Captura tots els events de ratolí i teclat de l'ultim cicle
        pantalla.processEvents();

        game.actualitza(deltaTime);

        // Actualitza la pantalla
        pantalla.update();

    } while (!Keyboard_GetKeyTrg(KEYBOARD_ESCAPE));
    // Sortim del bucle si pressionem ESC
    int punts = game.getPuntuacio();

    return punts;
}