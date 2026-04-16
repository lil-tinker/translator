#ifndef __SEMAN
#define __SEMAN

#include "defs.h"
#include "Scaner.h"

enum PrimitiveDataType {
	UndefinedType,
	IntegerType,
	DoubleType
};

enum TypeObject {
	ObjEmpty,       // пустая вершина
	ObjVar,         // простая переменная
	ObjStruct,      // объект структурного типа
	ObjTypeStruct,  // тип  «структура» 
	ObjFunct,       // функция
	ObjProg
};

union TDataValue {
	int dataAsInt;
	double dataAsDouble;
};

struct TData {
	PrimitiveDataType   dataType;      // тип  данного
	TDataValue  dataValue;          // значение
};

struct Node { // информация в вершине дерева
	TypeLex id; // идентификатор объекта
	TypeObject objType;
	TData data;
};

class Tree { // элемент семантической таблицы
private:
	Node* n;
	Tree* Up, * Left, * Right;
	static Tree* Cur;
	static TScaner* Sc;
public:
	static bool flagInterpret;
	Tree(Tree* l, Tree* r, Tree* u, Node* Data);
	Tree(TScaner* sc);
	~Tree();
	void SetLeft(Node* Data);
	void SetRight(Node* Data);
	Tree* GetRight();
	Tree* GetLeft();
	TData* GetData();
	static void SetCur(Tree* a); // установить текущий узел дерева
	static Tree* GetCur(); // получить значение текущего узла дерева
	static Tree* GetCurRL();
	static Tree* FindUp(TypeLex id);
	static Tree* FindRightLeft(Tree *k, TypeLex id);
	static Tree* FindUpOneLevel(TypeLex id);
	
	// СЕМАНТИЧЕСКИЕ ПОДПРОГРАММЫ
	
	static Tree* SemInclude(TypeLex  a, TypeObject t, PrimitiveDataType p); // занесение идентификатора a в таблицу с типом t
	static Tree* SemRightEmpty();
	static void SemIncludeEmpty();
	static PrimitiveDataType SemChoiceType(int Type);
	static void SemDeleteCO();
	static bool DupControl(TypeLex a); // проверка идентификатора а на повторное описание внутри блока
	static bool ValueInRange(int data);
	static bool ValueInRange(double data);
	static bool ValueInRange(TData* d);
	bool ValueIsNull();
	bool StructControl();
	bool TypeSimpleControl();
	bool TypeStructControl();
	void CopyStruct();
	static void CopyData(Tree* k, TData* d);
	void Print();
};
#endif