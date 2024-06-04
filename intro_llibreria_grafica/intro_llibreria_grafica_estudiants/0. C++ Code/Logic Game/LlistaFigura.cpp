#include "LlistaFigura.h"

LlistaFigura::~LlistaFigura()
{
	while (moviment1 != nullptr)
	{
		elimina();
	}
}

LlistaFigura::LlistaFigura(const LlistaFigura& l)
{
	moviment1 = nullptr;
	moviment2 = nullptr;

	NodeFigura* movimentProva1 = l.moviment1;
	NodeFigura* movimentProva2 = moviment1;

	while (movimentProva1 != nullptr)
	{
		movimentProva2 = insereix(movimentProva1->getNumero());
		movimentProva1 = movimentProva1->getSeguentFigura();
	}

}

LlistaFigura& LlistaFigura::operator=(const LlistaFigura& l)
{
	if (this != &l)
	{
		while (moviment1 != nullptr)
		{
			elimina();
		}

		NodeFigura* movimentProva1 = l.moviment1;
		NodeFigura* movimentProva2 = moviment1;

		while (movimentProva1 != nullptr)
		{
			movimentProva2 = insereix(movimentProva1->getNumero());
			movimentProva1 = movimentProva1->getSeguentFigura();
		}
	}

	return *this;
}

NodeFigura* LlistaFigura::insereix(const InfoFigura& numero)
{
	NodeFigura* movimentProva = new NodeFigura;

	if (movimentProva != nullptr)
	{
		movimentProva->setNumero(numero);
		movimentProva->setSeguentFigura(nullptr);

		if (moviment1 == nullptr)
		{
			moviment1 = movimentProva;
		}
		else
		{
			moviment2->setSeguentFigura(movimentProva);
		}
		moviment2 = movimentProva;
	}

	return movimentProva;
}

void LlistaFigura::elimina()
{
	NodeFigura* movimentProva;

	if (moviment1 == moviment2)
	{
		delete moviment1;
		moviment1 = nullptr;
		moviment2 = nullptr;
	}
	else
	{
		movimentProva = moviment1->getSeguentFigura();
		delete moviment1;
		moviment1 = movimentProva;
	}
}

int LlistaFigura::getmoviments() const
{
	int tipus = 0;
	NodeFigura* movimentProva = moviment1;
	while (movimentProva != NULL)
	{
		tipus++;
		movimentProva = movimentProva->getSeguentFigura();
	}

	return tipus;
}