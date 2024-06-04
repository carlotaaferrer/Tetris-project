#include "NodeMoviment.h"

class LlistaMoviment
{
public:


	bool esBuida() const { return m_moviment1 == nullptr; }
	NodeMoviment* insereix(const TipusMoviment& pt);
	void elimina();

	LlistaMoviment(const LlistaMoviment& l);
	LlistaMoviment& operator=(const LlistaMoviment& l);

	TipusMoviment getMoviment1() const { return m_moviment1->getNumero(); }
	int getMoviments() const;

	LlistaMoviment() { m_moviment1 = nullptr; }
	~LlistaMoviment();

private:
	NodeMoviment* m_moviment1;
	NodeMoviment* m_moviment2;
};