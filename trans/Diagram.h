#ifndef __DIAGRAM
#define __DIAGRAM

#include "Scaner.h"
#include "Semant.h"
class TDiagram {
private:
	TScaner* Sc;
	Tree* Root;
	int LookForward(int k);
	// функции СД:
	void DA();
	PrimitiveDataType T();
	void L(PrimitiveDataType type);
	void V(PrimitiveDataType type);
	void F();
	void FM();
	void CO();
	void OP();
	void IF();
	void A();
	void I();
	void E(TData* d);
	void XOR(TData* d);
	void AND(TData* d);
	void M(TData* d);
	void K(TData* d);
	void S(TData* d);
	void MU(TData* d);
	void U(TData* d);
	void H(TData* d);
	Tree* N();
	void TCons(TData* d);
public:
	TDiagram(TScaner* s);
	~TDiagram();
	void P(); // программа
};
#endif