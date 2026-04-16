#ifndef __SCANER
#define __SCANER

#include "defs.h"
class TScaner {
private:
	TypeLex filename;
	IM t;					  // исходный текст
	int uk, line, pos;		      // позиция в исходном тексте, номер строки и позиция в строке
	void IgnoreSymbol();
	void GetData();// ввод текста из  файла с заданным именем
	bool ScanE(int);
	bool ScanPtn(int);
public:
	const char* GetFilename();
	void PrintError(int, TypeLex);
	void SetLine(int);
	int GetLine();
	void SetPos(int);
	int GetPos();
	void SetUK(int);
	int GetUK();
	int Scaner(TypeLex);      // выделение очередной лексемы
	TScaner(const char*);
	~TScaner();
};
#endif