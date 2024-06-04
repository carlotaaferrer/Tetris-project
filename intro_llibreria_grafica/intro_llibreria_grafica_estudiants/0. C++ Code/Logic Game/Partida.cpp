#include "Partida.h"
#include "GraphicManager.h"
#include <fstream>

Partida::Partida()
{
    m_mode = MODE_NORMAL;
    m_temps = 0.0;
    m_puntuacio = 0;
    m_nivell = 1;
    m_vel = 1.0;
    m_partidaPerdida = false;
    srand(time(0));
}

void Partida::inicialitzaPartida(const string& nomFitxer, const string& nomFitxerFigures, const string& nomFitxerMoviments)
{
    if (m_mode == MODE_NORMAL)
    {
        m_partidaPerdida = m_joc.apareixFigura();
    }
    else
    {
        inicialitzaFiguresProva(nomFitxerFigures);
        inicialitzaMovimentsProva(nomFitxerMoviments);
        m_joc.inicialitzaPartida(nomFitxer);
    }
}

void Partida::inicialitzaFiguresProva(const string& nomFitxer)
{
    InfoFigura figura;
    int tipus;
    ifstream fitxer;

    fitxer.open(nomFitxer);

    if (fitxer.is_open())
    {
        fitxer >> tipus >> figura.fila >> figura.columna >> figura.gir;
        figura.tipus = TipusFigura(tipus);

        while (!fitxer.eof())
        {
            m_figura.insereix(figura);
            fitxer >> tipus >> figura.fila >> figura.columna >> figura.gir;
            figura.tipus = TipusFigura(tipus);
        }

        fitxer.close();
    }
}

void Partida::inicialitzaMovimentsProva(const string& nomFitxer)
{
    int tipus;
    ifstream fitxer;

    fitxer.open(nomFitxer);

    if (fitxer.is_open())
    {
        fitxer >> tipus;

        while (!fitxer.eof())
        {
            m_moviment.insereix(TipusMoviment(tipus));
            fitxer >> tipus;
        }

        fitxer.close();
    }
}


void Partida::actualitzaPartida(double deltaTime)
{
    int nFilesEliminades;

    if (Keyboard_GetKeyTrg(KEYBOARD_RIGHT))
    {
        m_joc.desplacamentFigura(1);
    }
    else
    {
        if (Keyboard_GetKeyTrg(KEYBOARD_LEFT))
            m_joc.desplacamentFigura(-1);
    }

    if (Keyboard_GetKeyTrg(KEYBOARD_UP))
    {
        m_joc.girarFigura(GIR_HORARI);
    }

    else
    {
        if (Keyboard_GetKeyTrg(KEYBOARD_DOWN))
            m_joc.girarFigura(GIR_ANTI_HORARI);
    }


    if (Keyboard_GetKeyTrg(KEYBOARD_SPACE))
    {
        nFilesEliminades = m_joc.colocarFigura();
        actualitzaPunts(nFilesEliminades);
        m_partidaPerdida = m_joc.apareixFigura();
        m_temps = 0.0;
    }
    else
    {
        m_temps += deltaTime;

        if (m_temps > m_vel)
        {
            nFilesEliminades = m_joc.baixarFigura();

            if (nFilesEliminades != -1)
            {
                m_partidaPerdida = m_joc.apareixFigura();
                actualitzaPunts(nFilesEliminades);
            }

            m_temps = 0.0;
        }
    }
}

void Partida::actualitzaProva(double deltaTime)
{
    m_temps = 0.0;
    TipusMoviment moviment;
    int nFilesEliminades;

    m_temps += deltaTime;

    if (m_temps > m_vel)
    {
        if (m_moviment.esBuida())
        {
            m_partidaPerdida = true;
        }
        else
        {
            moviment = m_moviment.getPrimer();
            m_moviment.elimina();

            switch (moviment)
            {
            case MOVIMENT_DRETA:
                m_joc.desplacamentFigura(1);
                break;

            case MOVIMENT_ESQUERRA:
                m_joc.desplacamentFigura(-1);
                break;

            case MOVIMENT_GIR_HORARI:
                m_joc.girarFigura(GIR_HORARI);
                break;

            case MOVIMENT_GIR_ANTI_HORARI:
                m_joc.girarFigura(GIR_ANTI_HORARI);
                break;

            case MOVIMENT_BAIXA_FINAL:
                nFilesEliminades = m_joc.colocarFigura();
                actualitzaPunts(nFilesEliminades);

                if (!m_figura.esBuida())
                {
                    InfoFigura figura = m_figura.getPrimer();
                    m_figura.elimina();
                    m_joc.crearFigura(figura);
                }
                else
                {
                    m_partidaPerdida = true;
                }
                break;

            case MOVIMENT_BAIXA:
                nFilesEliminades = m_joc.baixarFigura();

                if (nFilesEliminades != -1)
                {
                    actualitzaPunts(nFilesEliminades);

                    if (!m_figura.esBuida())
                    {
                        InfoFigura figura = m_figura.getPrimer();
                        m_figura.elimina();
                        m_joc.crearFigura(figura);
                    }
                    else
                    {
                        m_partidaPerdida = true;
                    }
                }
                break;

            default:
                break;
            }
        }

    }
}

void Partida::actualitza(double deltaTime)
{
    string msgPunts = "Puntuacio: " + to_string(m_puntuacio);
    string msgNivell = "Nivell: " + to_string(m_nivell);

    if (!m_partidaPerdida)
    {
        if (m_mode == MODE_NORMAL)
        {
            actualitzaPartida(deltaTime);
        }

        else
        {
            actualitzaProva(deltaTime);
        }

    }

    GraphicManager::getInstance()->drawSprite(GRAFIC_FONS, 0, 0, false);
    m_joc.dibuixaPartida();

    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, POS_X_PUNTUACIO, POS_Y_PUNTUACIO, 0.8, msgPunts);
    GraphicManager::getInstance()->drawFont(FONT_WHITE_30, POS_X_NIVELL, POS_Y_NIVELL, 0.8, msgNivell);

    if (m_partidaPerdida)
    {
        string msgFinal = "GAME OVER";
        GraphicManager::getInstance()->drawFont(FONT_WHITE_30, POS_X_FINAL_JOC, POS_Y_FINAL_JOC, 1.8, msgFinal);
    }
}

void Partida::actualitzaPunts(int nFilesEliminades)
{
    if (nFilesEliminades == 0)
        m_puntuacio += PUNTS_FIGURA;
    else
    {
        m_puntuacio += PUNTS_FILA;
        switch (nFilesEliminades)
        {
        case 2:
            m_puntuacio += DOBLE_FILA;
            break;
        case 3:
            m_puntuacio += TRIPLE_FILA;
            break;
        case 4:
            m_puntuacio += QUADRUPLE_FILA;
            break;
        }
    }
    if (m_puntuacio > (m_nivell * CANVI_NIVELL))
    {
        m_nivell += 1;
        m_vel *= CANVI_VELOCITAT;
    }
}