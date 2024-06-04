#include <stdlib.h>
#include "InfoJoc.h"


class NodeMoviment
{
public:

    NodeMoviment* getSeguentMoviment() { return m_seguentMoviment; }
    void setSeguentMoviment(NodeMoviment* seguentMoviment) { m_seguentMoviment = seguentMoviment; }
    TipusMoviment getNumero() { return m_numero; }
    void setNumero(const TipusMoviment& numero) { m_numero = numero; }

    NodeMoviment(const TipusMoviment& numero) { m_numero = numero; m_seguentMoviment = nullptr; }

    NodeMoviment() { m_seguentMoviment = nullptr; };
    ~NodeMoviment() {};

private:
    TipusMoviment m_numero;
    NodeMoviment* m_seguentMoviment;
};