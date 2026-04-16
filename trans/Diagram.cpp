#include "Diagram.h"
#include <stdio.h>
#include "cstring"
#include <cstdlib>
TDiagram::TDiagram(TScaner* s) {
	Sc = s;
	Root = new Tree(s);
}
TDiagram::~TDiagram() { delete Root; }
int TDiagram::LookForward(int k) {
	TypeLex l;
	int savedPointer = Sc->GetUK();
	int savedLine = Sc->GetLine();
	int savedPos = Sc->GetPos();
	int nextType = Sc->Scaner(l);
	for (int i = 1; i < k; i++) nextType = Sc->Scaner(l);
	Sc->SetUK(savedPointer);
	Sc->SetLine(savedLine);
	Sc->SetPos(savedPos);
	return nextType;
}
void TDiagram::P() {
	int t = LookForward(1);
	while (t == TInt || t == TDouble || t == TIdent || t == TStruct) {
		t = LookForward(2);
		if (t == TMain) FM();
		else DA();
		t = LookForward(1);
	}
	TypeLex l;
	t = Sc->Scaner(l);
	if (t == TEnd) {
		printf("Синтаксических ошибок не обнаружено.\n");
		Root->Print();
	}
	else Sc->PrintError(17, 0);
}
void TDiagram::DA() {
	TypeLex l;
	int t = LookForward(1);
	if (t == TStruct) {
		Sc->Scaner(l);
		t = Sc->Scaner(l);
		if (t != TIdent) Sc->PrintError(5, l);
		Tree::SemInclude(l, ObjTypeStruct, UndefinedType);
		t = Sc->Scaner(l);
		if (t != TFLS) Sc->PrintError(6, l);
		Tree* k = Tree::SemRightEmpty();
		F();
		t = Sc->Scaner(l);
		if (t != TFPS) Sc->PrintError(7, l);
		Tree::SetCur(k);
	}
	else if (t == TIdent) {
		TypeLex idnt;
		Sc->Scaner(idnt);
		t = Sc->Scaner(l);
		if (t != TIdent) Sc->PrintError(5, l);
		if (Tree::flagInterpret) {
			Tree* k = Tree::FindUp(idnt);
			if (k == NULL) Sc->PrintError(26, idnt);
			if (!k->TypeStructControl()) Sc->PrintError(20, idnt);
			Tree::SemInclude(l, ObjStruct, UndefinedType);
			k->CopyStruct();
		}
		t = LookForward(1);
		if (t == TFLS) {
			Sc->Scaner(l);
			I();
			Sc->Scaner(l);
		}
	}
	else { L(T()); }
	t = Sc->Scaner(l);
	if (t != TTZpt) Sc->PrintError(9, l);
}
void TDiagram::A() {
	Tree* k = N();
	TypeLex l;
	int t = Sc->Scaner(l);
	if (t != TSave) Sc->PrintError(8, l);
	E(k->GetData());
}
Tree* TDiagram::N() {
	TypeLex l, idnt;
	Sc->Scaner(idnt);
	Tree* k = NULL;
	if (Tree::flagInterpret) {
		k = Tree::FindUp(idnt);
		if (k == NULL) Sc->PrintError(22, idnt);
	}
	int t = LookForward(1);
	if (t == TPnt) {
		if (Tree::flagInterpret) if (!k->StructControl()) Sc->PrintError(24, idnt);
		Sc->Scaner(l);
		t = Sc->Scaner(l);
		if (t != TIdent) Sc->PrintError(5, l);
		if (Tree::flagInterpret) {
			k = Tree::FindRightLeft(k, l);
			if (k == NULL) Sc->PrintError(25, l);
			return k;
		}
	}
	else if (Tree::flagInterpret) if (!k->TypeSimpleControl()) Sc->PrintError(23, idnt);
	return k;
}
PrimitiveDataType TDiagram::T() {
	TypeLex l;
	int t = Sc->Scaner(l);
	return Tree::SemChoiceType(t);
}
void TDiagram::L(PrimitiveDataType type) {
	TypeLex l; int t, uk1;
	do {
		V(type);
		uk1 = Sc->GetUK();
		t = Sc->Scaner(l);
	} while (t == TZpt);
	Sc->SetUK(uk1);
}
void TDiagram::V(PrimitiveDataType type) {
	TypeLex l;
	int t = Sc->Scaner(l);
	if (t != TIdent) Sc->PrintError(5, l);
	Tree* k = Tree::SemInclude(l, ObjVar, type);
	t = LookForward(1);
	if (t == TSave) {
		Sc->Scaner(l);
		E(k->GetData());
	}
}
void TDiagram::F() {
	TypeLex l;
	int t = LookForward(1);
	while (t == TInt || t == TDouble) {
		L(T());
		t = Sc->Scaner(l);
		if (t != TTZpt) Sc->PrintError(9, l);
		t = LookForward(1);
	}
}
void TDiagram::FM() {
	TypeLex l;
	int t = Sc->Scaner(l);
	if (t != TInt) Sc->PrintError(14, l);
	Sc->Scaner(l);
	Tree::SemInclude(l, ObjFunct, IntegerType);
	t = Sc->Scaner(l);
	if (t != TLS) Sc->PrintError(12, l);
	t = Sc->Scaner(l);
	if (t != TPS) Sc->PrintError(13, l);
	CO();
}
void TDiagram::CO() {
	TypeLex l;
	int t = Sc->Scaner(l);
	if (t != TFLS) Sc->PrintError(6, l);
	Tree* k = Tree::SemRightEmpty();
	t = LookForward(1);
	while (t != TFPS && t != TEnd) {
		if (t == TInt || t == TDouble || t == TStruct) DA();
		else if (t == TIdent) {
			t = LookForward(2);
			if (t == TIdent) DA();
			else OP();
		}
		else OP();
		t = LookForward(1);
	}
	t = Sc->Scaner(l);
	if (t != TFPS) Sc->PrintError(7, l);
	Tree::SetCur(k);
}
void TDiagram::OP() {
	TypeLex l;
	int t = LookForward(1);
	if (t == TIf) IF();
	else if (t == TFLS) {
		Tree::SemIncludeEmpty();
		CO();
		Tree::SemDeleteCO();
	}
	else {
		if (t == TIdent) A();
		t = Sc->Scaner(l);
		if (t != TTZpt) Sc->PrintError(9, l);
	}
}
void TDiagram::IF() {
	TypeLex l;
	Sc->Scaner(l);
	int t = Sc->Scaner(l);
	if (t != TLS) Sc->PrintError(12, l);
	int localFlInt = Tree::flagInterpret;
	TData d;
	if (Tree::flagInterpret) d.dataType = IntegerType;
	E(&d);
	if (Tree::flagInterpret && (d.dataValue.dataAsInt != 0)) Tree::flagInterpret = 1;
	else Tree::flagInterpret = 0;
	t = Sc->Scaner(l);
	if (t != TPS) Sc->PrintError(13, l);
	OP();
	t = LookForward(1);
	if (localFlInt) Tree::flagInterpret = 1 - Tree::flagInterpret;
	if (t == TElse) {
		Sc->Scaner(l);
		OP();
	}
	Tree::flagInterpret = localFlInt;
}
void TDiagram::I() {
	TypeLex l;
	int t = LookForward(1);
	Tree* k = Tree::GetCurRL();
	while (t != TFPS) {
		if (Tree::flagInterpret && k == NULL) {
			t = Sc->Scaner(l);
			if (t != TCons10 && t != TCons16 && t != TCons17 && t != TIdent) strcpy_s(l, sizeof(l), "");
			Sc->PrintError(21, l);
		}
		E(k->GetData());
		k = k->GetLeft();
		t = LookForward(1);
		if (t == TZpt) Sc->Scaner(l);
		t = LookForward(1);
	}
}
void TDiagram::TCons(TData* d) {
	TypeLex l;
	int t = Sc->Scaner(l);
	switch (t) {
		case TCons10: {
			if (Tree::flagInterpret) {
				int dataInt = atoi(l);
				if (!Tree::ValueInRange(dataInt)) Sc->PrintError(28, l);
				if (d->dataType == DoubleType) d->dataValue.dataAsDouble = dataInt;
				else {
					d->dataValue.dataAsInt = dataInt;
					d->dataType = IntegerType;
				}
			}
			break;
		}
		case TCons16:
		case TCons17: {
			if (Tree::flagInterpret) {
				double dataDouble = atof(l);
				if (!Tree::ValueInRange(dataDouble)) Sc->PrintError(29, l);
				if (d->dataType == IntegerType) d->dataValue.dataAsInt = dataDouble;
				else {
					d->dataValue.dataAsDouble = dataDouble;
					d->dataType = DoubleType;
				}
			}
			break;
		}
		default: Sc->PrintError(16, l); break;
	}
}
void TDiagram::E(TData* d) {
	PrimitiveDataType pdt = UndefinedType;
	if (Tree::flagInterpret) PrimitiveDataType pdt = d->dataType;
	TypeLex l;
	XOR(d);
	int t = LookForward(1);
	while (t == TOr) {
		Sc->Scaner(l);
		TData* d1 = new TData;
		XOR(d1);
		if (Tree::flagInterpret) {
			if (d->dataType == IntegerType)
				if (d1->dataType == IntegerType)
					d->dataValue.dataAsInt = d->dataValue.dataAsInt | d1->dataValue.dataAsInt;
				else
					d->dataValue.dataAsInt = d->dataValue.dataAsInt | (int)d1->dataValue.dataAsDouble;
			else {
				d->dataType = IntegerType;
				if (d1->dataType == IntegerType)
					d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble | d1->dataValue.dataAsInt;
				else
					d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble | (int)d1->dataValue.dataAsDouble;
			}
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		delete d1;
		t = LookForward(1);
	}
	if (Tree::flagInterpret) {
		PrimitiveDataType dt = d->dataType;
		if (pdt == IntegerType)
			if (dt == DoubleType) {
				d->dataType = pdt;
				d->dataValue.dataAsInt = d->dataValue.dataAsDouble;
			}
			else if (pdt == DoubleType)
				if (dt == IntegerType) {
					d->dataType = pdt;
					d->dataValue.dataAsDouble = d->dataValue.dataAsInt;
				}
	}
}
void TDiagram::XOR(TData* d) {
	TypeLex l;
	AND(d);
	int t = LookForward(1);
	while (t == TXor) {
		Sc->Scaner(l);
		TData* d1 = new TData;
		AND(d1);
		if (Tree::flagInterpret) {
			if (d->dataType == IntegerType)
				if (d1->dataType == IntegerType)
					d->dataValue.dataAsInt = d->dataValue.dataAsInt ^ d1->dataValue.dataAsInt;
				else
					d->dataValue.dataAsInt = d->dataValue.dataAsInt ^ (int)d1->dataValue.dataAsDouble;
			else {
				d->dataType = IntegerType;
				if (d1->dataType == IntegerType)
					d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble ^ d1->dataValue.dataAsInt;
				else
					d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble ^ (int)d1->dataValue.dataAsDouble;
			}
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		delete d1;
		t = LookForward(1);
	}
}
void TDiagram::AND(TData* d) {
	TypeLex l;
	M(d);
	int t = LookForward(1);
	while (t == TAnd) {
		Sc->Scaner(l);
		TData* d1 = new TData;
		M(d1);
		if (Tree::flagInterpret) {
			if (d->dataType == IntegerType)
				if (d1->dataType == IntegerType)
					d->dataValue.dataAsInt = d->dataValue.dataAsInt & d1->dataValue.dataAsInt;
				else
					d->dataValue.dataAsInt = d->dataValue.dataAsInt & (int)d1->dataValue.dataAsDouble;
			else {
				d->dataType = IntegerType;
				if (d1->dataType == IntegerType)
					d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble & d1->dataValue.dataAsInt;
				else
					d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble & (int)d1->dataValue.dataAsDouble;
			}
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		delete d1;
		t = LookForward(1);
	}
}
void TDiagram::M(TData* d) {
	TypeLex l;
	K(d);
	int t = LookForward(1);
	while (t == TEQ || t == TNEQ) {
		Sc->Scaner(l);
		TData* d1 = new TData;
		K(d1);
		if (Tree::flagInterpret) {
			if (t == TEQ)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt == d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsInt == d1->dataValue.dataAsDouble;
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble == d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble == d1->dataValue.dataAsDouble;
				}
			if (t == TNEQ)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt != d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsInt != d1->dataValue.dataAsDouble;
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble != d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble != d1->dataValue.dataAsDouble;
				}
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		t = LookForward(1);
		delete d1;
	}
}
void TDiagram::K(TData* d) {
	TypeLex l;
	S(d);
	int t = LookForward(1);
	while (t == TLT || t == TLE || t == TGT || t == TGE) {
		Sc->Scaner(l);
		TData* d1 = new TData;
		S(d1);
		if (Tree::flagInterpret) {
			if (t == TLT)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt < d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsInt < d1->dataValue.dataAsDouble;
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble < d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble < d1->dataValue.dataAsDouble;
				}
			if (t == TLE)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt <= d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsInt <= d1->dataValue.dataAsDouble;
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble <= d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble <= d1->dataValue.dataAsDouble;
				}
			if (t == TGT)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt > d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsInt > d1->dataValue.dataAsDouble;
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble > d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble > d1->dataValue.dataAsDouble;
				}
			if (t == TGE)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt >= d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsInt >= d1->dataValue.dataAsDouble;
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble >= d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsInt = d->dataValue.dataAsDouble >= d1->dataValue.dataAsDouble;
				}
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		t = LookForward(1);
		delete d1;
	}
}
void TDiagram::S(TData* d) {
	TypeLex l;
	MU(d);
	int t = LookForward(1);
	while (t == TPlus || t == TMinus) {
		Sc->Scaner(l);
		TData* d1 = new TData;
		MU(d1);
		if (Tree::flagInterpret) {
			if (t == TPlus)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt + d1->dataValue.dataAsInt;
					else {
						d->dataType = DoubleType;
						d->dataValue.dataAsDouble = d->dataValue.dataAsInt + d1->dataValue.dataAsDouble;
					}
				else
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble + d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble + d1->dataValue.dataAsDouble;
			if (t == TMinus)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsInt = d->dataValue.dataAsInt - d1->dataValue.dataAsInt;
					else {
						d->dataType = DoubleType;
						d->dataValue.dataAsDouble = d->dataValue.dataAsInt - d1->dataValue.dataAsDouble;
					}
				else
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble - d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble - d1->dataValue.dataAsDouble;
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		t = LookForward(1);
		delete d1;
	}
}
void TDiagram::MU(TData* d) {
	TypeLex l;
	U(d);
	int t = LookForward(1);
	while (t == TMult || t == TDiv || t == TMod) {	
		Sc->Scaner(l);
		TData* d1 = new TData;
		U(d1);
		if (Tree::flagInterpret) {
			if (t == TMult)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType) 
						d->dataValue.dataAsInt = d->dataValue.dataAsInt * d1->dataValue.dataAsInt;
					else {
						d->dataType = DoubleType;
						d->dataValue.dataAsDouble = d->dataValue.dataAsInt * d1->dataValue.dataAsDouble;
					}
				else
					if (d1->dataType == IntegerType)
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble * d1->dataValue.dataAsInt;
					else
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble * d1->dataValue.dataAsDouble;
			if (t == TDiv)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType) {
						if (d1->dataValue.dataAsInt == 0) Sc->PrintError(30, 0);
						d->dataValue.dataAsInt = d->dataValue.dataAsInt / d1->dataValue.dataAsInt;
					}
					else {
						if (fabs(d1->dataValue.dataAsDouble) < 1e-12) Sc->PrintError(30, 0);
						d->dataType = DoubleType;
						d->dataValue.dataAsDouble = d->dataValue.dataAsInt / d1->dataValue.dataAsDouble;
					}
				else
					if (d1->dataType == IntegerType) {
						if (d1->dataValue.dataAsInt == 0) Sc->PrintError(30, 0);
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble / d1->dataValue.dataAsInt;
					}
					else {
						if (fabs(d1->dataValue.dataAsDouble) < 1e-12) Sc->PrintError(30, 0);
						d->dataValue.dataAsDouble = d->dataValue.dataAsDouble / d1->dataValue.dataAsDouble;
					}
			if (t == TMod)
				if (d->dataType == IntegerType)
					if (d1->dataType == IntegerType) {
						if (d1->dataValue.dataAsInt == 0) Sc->PrintError(30, 0);
						d->dataValue.dataAsInt = d->dataValue.dataAsInt % d1->dataValue.dataAsInt;
					}
					else {
						if ((int)d1->dataValue.dataAsDouble == 0) Sc->PrintError(30, 0);
						d->dataValue.dataAsInt = d->dataValue.dataAsInt % (int)d1->dataValue.dataAsDouble;
					}
				else {
					d->dataType = IntegerType;
					if (d1->dataType == IntegerType) {
						if (d1->dataValue.dataAsInt == 0) Sc->PrintError(30, 0);
						d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble % d1->dataValue.dataAsInt;
					}
					else {
						if ((int)d1->dataValue.dataAsDouble == 0) Sc->PrintError(30, 0);
						d->dataValue.dataAsInt = (int)d->dataValue.dataAsDouble % (int)d1->dataValue.dataAsDouble;
					}
				}
			if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
		}
		t = LookForward(1);
		delete d1;
	}
}
void TDiagram::U(TData* d) {
	int t = LookForward(1);
	TypeLex l;
	if (t == TPlus || t == TMinus || t == TNeg) Sc->Scaner(l);
	H(d);
	if (Tree::flagInterpret) {
		if (t == TMinus)
			if (d->dataType == IntegerType) d->dataValue.dataAsInt = -d->dataValue.dataAsInt;
			else d->dataValue.dataAsDouble = -d->dataValue.dataAsDouble;
		else if (t == TNeg)
			if (d->dataType == IntegerType) d->dataValue.dataAsInt = ~d->dataValue.dataAsInt;
			else {
				d->dataType = IntegerType;
				d->dataValue.dataAsInt = ~(int)(d->dataValue.dataAsDouble);
			}
		if (!Tree::ValueInRange(d)) Sc->PrintError(31, 0);
	}
}
void TDiagram::H(TData* d) {
	TypeLex l;
	int t = LookForward(1);
	if (t == TIdent) Tree::CopyData(N(), d);
	else if (t == TLS) {
		Sc->Scaner(l);
		E(d);
		t = Sc->Scaner(l);
		if (t != TPS) Sc->PrintError(13, l);
	}
	else TCons(d);
}