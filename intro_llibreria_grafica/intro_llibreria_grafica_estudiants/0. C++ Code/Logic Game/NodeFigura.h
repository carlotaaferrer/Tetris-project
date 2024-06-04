#include <stdlib.h>
#include "InfoJoc.h"


class NodeFigura
{
public:

    NodeFigura* getSeguentFigura() { return m_seguentFigura; }
    void setSeguentFigura(NodeFigura* seguentFigura) { m_seguentFigura = seguentFigura; }
    InfoFigura getNumero() { return m_numero; }
    void setNumero(const InfoFigura& numero) { m_numero = numero; }

    NodeFigura(const InfoFigura& numero) { m_numero = numero; m_seguentFigura = nullptr; }

    NodeFigura() { m_seguentFigura = nullptr; };
    ~NodeFigura() {};

private:
    InfoFigura m_numero;
    NodeFigura* m_seguentFigura;
};