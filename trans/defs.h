#ifndef __DEFS
#define __DEFS

#define MaxText 100000 // максимальная длина текста
#define MaxLex 20 // максимальная длина лексемы
#define CountKeys 6
typedef char IM[MaxText]; // текст исходного модуля
typedef char TypeLex[MaxLex+2]; // лексема

#define INT_MIN_VAL         -32768
#define INT_MAX_VAL         32767

#define DOUBLE_MIN_VAL		-3.4e38
#define DOUBLE_MAX_VAL		3.4e38

// идентификатор
#define TIdent				1
// константы
#define TCons10				10
#define TCons16				16
#define TCons17				17
// ключевые слова
#define TDouble				20
#define TInt				21
#define TIf					22
#define TElse				23
#define TStruct				24
#define TMain				25
// знаки операций
#define TLT					30
#define TLE					31
#define TGT					32
#define TGE					33
#define TEQ					34
#define TNEQ				35
#define TPlus				36
#define TMinus				37
#define TMult				38
#define TDiv				39
#define TMod				40
#define TSave				41
#define TNeg				42
#define TAnd				43
#define TXor				44
#define TOr					45
// специальные знаки
#define TZpt				50
#define TPnt 				51
#define TTZpt				52
#define TLS					53
#define TPS					54
#define TFLS				55
#define TFPS				56
// ошибочный символ
#define TError				100
// конец исходного модуля
#define TEnd				200

struct KeyValuePair {
	int key;
	TypeLex lex;
};
const KeyValuePair KVP[] = { 
	{TDouble, "double"}, 
	{TInt, "int"}, 
	{TIf, "if"},
	{TElse, "else"}, 
	{TStruct, "struct"}, 
	{TMain, "main"} };
#endif