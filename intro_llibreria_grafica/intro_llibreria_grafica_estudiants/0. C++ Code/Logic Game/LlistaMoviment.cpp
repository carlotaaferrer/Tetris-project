#include "LlistaMoviment.h"

LlistaMoviment::~LlistaMoviment()
{
	while (m_moviment1 != nullptr)
	{
		elimina();
	}
}

LlistaMoviment::LlistaMoviment(const LlistaMoviment& l)
{
	m_moviment1 = nullptr;
	m_moviment2 = nullptr;

	NodeMoviment* movimentProva1 = l.m_moviment1;
	NodeMoviment* movimentProva2 = m_moviment1;

	while (movimentProva1 != nullptr)
	{
		movimentProva2 = insereix(movimentProva1->getNumero());
		movimentProva1 = movimentProva1->getSeguentMoviment();
	}

}

LlistaMoviment& LlistaMoviment::operator=(const LlistaMoviment& l)
{
	if (this != &l)
	{
		while (m_moviment1 != nullptr)
		{
			elimina();
		}

		NodeMoviment* movimentProva1 = l.m_moviment1;
		NodeMoviment* movimentProva2 = m_moviment1;

		while (movimentProva1 != nullptr)
		{
			movimentProva2 = insereix(movimentProva1->getNumero());
			movimentProva1 = movimentProva1->getSeguentMoviment();
		}
	}
	return *this;
}

NodeMoviment* LlistaMoviment::insereix(const TipusMoviment& numero)
{
	NodeMoviment* movimentProva = new NodeMoviment;
	if (movimentProva != nullptr)
	{
		movimentProva->setNumero(numero);
		movimentProva->setSeguentMoviment(nullptr);

		if (m_moviment1 == nullptr)
		{
			m_moviment1 = movimentProva;
		}
		else
		{
			m_moviment2->setSeguentMoviment(movimentProva);
		}
		m_moviment2 = movimentProva;
	}

	return movimentProva;
}

void LlistaMoviment::elimina()
{
	NodeMoviment* movimentProva;
	if (m_moviment1 == m_moviment2)
	{
		delete m_moviment1;
		m_moviment1 = nullptr;
		m_moviment2 = nullptr;
	}
	else
	{
		movimentProva = m_moviment1->getSeguentMoviment();
		delete m_moviment1;
		m_moviment1 = movimentProva;
	}
}

int LlistaMoviment::getMoviments() const
{
	int tipus = 0;
	NodeMoviment* movimentProva = m_moviment1;

	while (movimentProva != NULL)
	{
		tipus++;
		movimentProva = movimentProva->getSeguentMoviment();
	}

	return tipus;
}