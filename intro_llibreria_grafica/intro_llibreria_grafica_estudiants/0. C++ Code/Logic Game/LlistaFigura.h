#include "NodeFigura.h"

class LlistaFigura
{
public:



	InfoFigura getPrimer() const { return moviment1->getNumero(); }
	void elimina();

	LlistaFigura& operator=(const LlistaFigura& l);
	NodeFigura* insereix(const InfoFigura& pt);
	bool esBuida() const { return moviment1 == nullptr; }

	LlistaFigura() { moviment1 = nullptr; }
	~LlistaFigura();
	LlistaFigura(const LlistaFigura& l);

	int getmoviments() const;

private:
	NodeFigura* moviment1;
	NodeFigura* moviment2;
};