#include <iostream>
#include <string>
#include <conio.h>
#include "./Tetris.h"
#include <mmsystem.h> 
#pragma comment(lib, "winmm.lib")

#define SDL_MAIN_HANDLED
#include <windows.h>

#include "../Graphic Lib/libreria.h"
#include "../Graphic Lib/NFont/NFont.h"

using namespace std;

void mostraMenu()
{
    cout << endl;

    cout << ".___________. ________.___________..______       __       _______." << endl;
    cout << "|           ||   ____||           ||   _  /     |  |     /       |" << endl;
    cout << "`---|  |----`|  |__   `---|  |----`|  |_)  |    |  |    |   (----`" << endl;
    cout << "    |  |     |   __|      |  |     |      /     |  |     /   / " << endl;
    cout << "    |  |     |  |____     |  |     |  |/  (----.|  | .----)   | " << endl;
    cout << "    |__|     |_______|    |__|     | _| `._____||__| |_______/ " << endl;

    cout << endl;

    cout << "------------------------------------------------------------------" << endl;
    cout << "Entra 1 per jugar una partida" << endl;
    cout << "Entra 2 per executar el mode de test" << endl;
    cout << "Entra 3 per veure les puntuacions" << endl;
    cout << "Entra 4 per sortir del joc" << endl;
}

void llegeixNomFitxers(string& nomInicial, string& nomFigures, string& nomMoviments)
{
    cout << "Nom del fitxer amb l'estat inicial del tauler: ";
    getline(cin, nomInicial);
    nomInicial = "./data/Games/" + nomInicial;
    cout << "Nom del fitxer amb la sequencia de figures: ";
    getline(cin, nomFigures);
    nomFigures = "./data/Games/" + nomFigures;
    cout << "Nom del fitxer amb la sequencia de moviments: ";
    getline(cin, nomMoviments);
    nomMoviments = "./data/Games/" + nomMoviments;
}

int main(int argc, const char* argv[])
{
    SDL_SetMainReady();
    SDL_Init(SDL_INIT_VIDEO);

    Screen pantalla(SCREEN_SIZE_X, SCREEN_SIZE_Y);

    Tetris tetris("./data/Games/puntuacions.txt");
    bool sortir = false;
    string nomInicial, nomFigures, nomMoviments, nomJugador;
    int punts;

    while (!sortir)
    {
        mostraMenu();
        char opcio = _getch();

        switch (opcio)
        {
        case '1':
            PlaySound(TEXT("./data/Audio/tetris-theme-korobeiniki-rearranged-arr-for-strings-185592.wav"), NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);
            punts = tetris.jocPartida(pantalla, MODE_NORMAL, "", "", "");
            cout << "Nom del jugador: ";
            cin >> nomJugador;
            tetris.actualitzaPunts(nomJugador, punts);
            break;
        case '2':
            Sleep(500);
            llegeixNomFitxers(nomInicial, nomFigures, nomMoviments);
            punts = tetris.jocPartida(pantalla, MODE_TEST, nomInicial, nomFigures, nomMoviments);
            break;
        case '3':
            tetris.puntuacio();
            break;
        case '4':
            sortir = true;
            break;
        default:
            cout << "OPCIO INCORRECTA" << endl;
        }
    }
    tetris.llistaPunts("./data/Games/puntuacions.txt");

    SDL_Quit();

    return 0;
}