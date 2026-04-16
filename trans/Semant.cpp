#include "Semant.h"
#include "cstring"
#include <stdio.h>
#include "cstdlib"
#include <float.h>
Tree* Tree::Cur = nullptr;
TScaner* Tree::Sc = nullptr;
bool Tree::flagInterpret = true;
Tree::Tree(Tree* l, Tree* r, Tree* u, Node* d) {
	n = new Node();
	Up = u; Left = l; Right = r;
	memcpy(n, d, sizeof(Node));
}
Tree::Tree(TScaner* sc) {
	n = new Node();
	Up = NULL; Left = NULL; Right = NULL;
	n->objType = ObjProg;
	n->data.dataType = UndefinedType;
	
	strcpy_s(n->id, sizeof(n->id), sc->GetFilename());
	strcpy_s(n->id, sizeof(n->id), sc->GetFilename());
	
	Cur = this;
	Sc = sc;
}
void Tree::SetCur(Tree* a) { if (flagInterpret) Cur = a; }
Tree* Tree::GetCur() { if (!flagInterpret) return NULL; return Cur; }
Tree* Tree::GetCurRL() { if (!flagInterpret) return NULL; return Cur->Right->Left; }
Tree* Tree::GetRight() { if (!flagInterpret) return NULL; return Right;}
Tree* Tree::GetLeft() { if (!flagInterpret) return NULL; return Left; }
void Tree::SetLeft(Node* Data) {
	Tree* a = new Tree(NULL, NULL, this, Data);
	Left = a;
}
void Tree::SetRight(Node* Data) {
	Tree* a = new Tree(NULL, NULL, this, Data);
	Right = a;
}
void Tree::Print() {
	if (n->objType == ObjEmpty) printf("Пустая вершина----->");
	else {
		printf("Вершина %s: " , n->id);
		switch (n->objType) {
			case ObjFunct: printf("функция"); break;
			case ObjTypeStruct: printf("структурный тип"); break;
			case ObjStruct: printf("структура"); break;
			case ObjProg: printf("программа"); break;
			case ObjVar: printf("переменная");
				if (n->data.dataType == IntegerType) {
					printf(" int");
					if (!ValueIsNull()) printf("=%d", n->data.dataValue.dataAsInt);
				}
				else {
					printf(" double");
					if (!ValueIsNull()) printf("=%e", n->data.dataValue.dataAsDouble);
				}
				break;
		}
		printf("----->");
	}
	if (Left != NULL) 
		if (Left->n->objType == ObjEmpty) printf("\tслева пустая вершина");
		else printf("\tслева данные %s:", Left->n->id);
	if (Right != NULL)
		if (Right->n->objType == ObjEmpty) printf("\tсправа пустая вершина");
		else printf("\tслева данные %s:", Right->n->id);
	printf("\n");
	if (Left != NULL) Left->Print();
	if (Right != NULL) Right->Print();
}
Tree* Tree::FindUp(TypeLex id) {
	Tree* i = Cur;
	while ((i != NULL) && (strcmp(id, i->n->id) != 0)) i = i->Up;
	return i;
}
bool Tree::ValueIsNull() {
	if (n->data.dataType == IntegerType) if (n->data.dataValue.dataAsInt == INT_MAX) return true;
	if ((fabs(n->data.dataValue.dataAsDouble - DBL_MAX) < 1e-10)) return true;
	return false;
}
bool Tree::ValueInRange(int data) {
	if (data < INT_MIN_VAL || data > INT_MAX_VAL) return false;
	return true;
}
bool Tree::ValueInRange(TData * d) {
	if (d->dataType == IntegerType)
		return ValueInRange(d->dataValue.dataAsInt);
	return ValueInRange(d->dataValue.dataAsDouble);
}
bool Tree::ValueInRange(double data) {
	if (data < DOUBLE_MIN_VAL || data > DOUBLE_MAX_VAL) return false;
	return true;
}
PrimitiveDataType Tree::SemChoiceType(int Type) {
	if (!flagInterpret) return UndefinedType;
	if (Type == TInt) return IntegerType;
	return DoubleType;
}
Tree* Tree::SemInclude(TypeLex a, TypeObject t, PrimitiveDataType p) { // занесение идентификатора a в таблицу с типом t
	if (!flagInterpret) return NULL;
	if (!DupControl(a)) Sc->PrintError(19, a);
	Node b;
	strcpy_s(b.id, sizeof(b.id), a);
	b.objType = t;
	b.data.dataType = p;
	if (t == ObjVar)
		if (p == IntegerType) b.data.dataValue.dataAsInt = INT_MAX;
		else b.data.dataValue.dataAsDouble = DBL_MAX;
	Cur->SetLeft(&b);
	Cur = Cur->Left;
	return Cur;
}
void Tree::CopyStruct() {
	Tree* cur = SemRightEmpty();
	Tree* item = Right->Left;
	while (item != NULL) {
		Cur->SetLeft(item->n);
		Cur = Cur->Left;
		item = item->Left;
	}
	Cur = cur;
}
Tree* Tree::SemRightEmpty() {
	if (!flagInterpret) return NULL;
	Tree* k = Cur;
	Node b;
	b.objType = ObjEmpty;
	Cur->SetRight(&b);
	Cur = Cur->Right;
	return k;
}
void Tree::SemIncludeEmpty() {
	if (!flagInterpret) return;
	Node b;
	b.objType = ObjEmpty;
	Cur->SetLeft(&b);
	Cur = Cur->Left;
}
void Tree::SemDeleteCO() {
	if (!flagInterpret) return;
	Cur = Cur->Up;
	delete Cur->Left;
	Cur->Left = NULL;
}
bool Tree::DupControl(TypeLex a) {
	if (FindUpOneLevel(a) == NULL) return true;
	return false;
}
bool Tree::StructControl() {
	if (n->objType == ObjStruct) return true;
	return false;
}
bool Tree::TypeSimpleControl() {
	if (n->objType == ObjVar) return true;
	return false;
}
bool Tree::TypeStructControl() {
	if (n->objType == ObjTypeStruct) return true;
	return false;
}
Tree* Tree::FindUpOneLevel(TypeLex id) {
	Tree* i = Cur;
	while (i != NULL) {
		if (strcmp(id, i->n->id) == 0) return i;
		if (i->Up != NULL) if (i->Up->Right == i) break;
		i = i->Up;
	}
	return NULL;
}
Tree* Tree::FindRightLeft(Tree* k, TypeLex id) {
	k = k->Right->Left;
	while (k != NULL) {
		if (strcmp(id, k->n->id) == 0) return k;
		k = k->Left;
	}
	return NULL;
}
void Tree::CopyData(Tree* k, TData* d) {
	if (!flagInterpret) return;
	Node* kn = k->n;
	if (k->ValueIsNull()) Sc->PrintError(27, kn->id);
	TData knd = kn->data;
	PrimitiveDataType arg = d->dataType;
	if (arg == knd.dataType) memcpy(d, &knd, sizeof(TData));
	else
		if (arg == IntegerType) d->dataValue.dataAsInt = knd.dataValue.dataAsDouble;
		else d->dataValue.dataAsDouble = knd.dataValue.dataAsInt;
}
TData* Tree::GetData() {
	if (!flagInterpret) return NULL;
	return &n->data;
}
Tree::~Tree() {
	if (Right != nullptr) delete Right;
	if (Left != nullptr) delete Left;
	delete n;
}