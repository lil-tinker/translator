#include "Scaner.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
TScaner::TScaner(const char* file) {
	strcpy_s(filename, sizeof(filename), file);
	GetData();
	SetUK(0);
	SetLine(1);
	SetPos(0);
}
TScaner::~TScaner(){}
void TScaner::GetData() { // ввод файла с исходным модулем
	FILE* in;
	fopen_s(&in, filename, "r");
	if (in == NULL) exit(1);
	int i = 0;
	while (i < MaxText - 1 && fscanf_s(in, "%c", &t[i], 1) == 1) i++;
	t[i] = '\0';
	fclose(in);
}
const char* TScaner::GetFilename() {
	return filename;
}
void TScaner::IgnoreSymbol() {
	while (t[uk] == ' ' || t[uk] == '\n' || t[uk] == '\t') {
		if (t[uk] == '\n') {
			line++;
			SetPos(0);
		}
		else if (t[uk] == '\t') pos += 4;
		else pos++;
		uk++; // пропуск незначащих элементов
	}
	if (t[uk] == '/') { // начался комментарий, надо пропустить текст до '\n'
		if (t[uk + 1] == '/') {
			while ((t[uk] != '\n') && (t[uk] != '\0')) { uk++; pos++; }
			IgnoreSymbol();
		}
		else if (t[uk + 1] == '*') {
			uk += 2;
			pos += 2;
			while (t[uk] != '\0') {
				if (t[uk] == '*') {
					if (t[uk + 1] == '/') {
						uk += 2;
						pos += 2;
						IgnoreSymbol();
						break;
					}
				}
				pos++;
				if (t[uk] == '\n') {
					line++;
					SetPos(0);
				}
				else if (t[uk] == '\t') pos += 4;
				uk++;
			}
		}
	}
}
void TScaner::SetUK(int i) { uk = i; }
void TScaner::SetLine(int i) { line = i; }
void TScaner::SetPos(int i) { pos = i; }
bool TScaner::ScanE(int g) {
	uk++;
	if (t[uk] == '+' || t[uk] == '-') uk++;
	if (t[uk] >= '0' && t[uk] <= '9') {
		while (t[uk] >= '0' && t[uk] <= '9') uk++;
		if (uk - g < MaxLex) return true;
	}
	return false;
}
bool TScaner::ScanPtn(int g) {
	uk++;
	while (t[uk] >= '0' && t[uk] <= '9') uk++;
	if (t[uk] == 'E') {
		if (ScanE(g)) return true;
	}
	return false;
}
int TScaner::GetUK() { return uk; }
int TScaner::GetLine() { return line; }
int TScaner::GetPos() { return pos; }
void TScaner::PrintError(int i, TypeLex l) {   //выдать сообщение об ошибке 
	printf("Строка %d позиция %d:\n", GetLine(), GetPos());
	if      (i == 0)  printf("Неизвестный символ \"%s\"\n", l);
	else if (i == 1)  printf("Длинная лексема идентификатора\n");
	else if (i == 2)  printf("Длинная лексема константы (Const10)\n");
	else if (i == 3)  printf("Длинная лексема константы (Const16)\n");
	else if (i == 4)  printf("Длинная лексема константы (Const17)\n");

	else if (i == 5)  printf("Ожидался идентификатор, встречено %s\n", l);
	else if (i == 6)  printf("Ожидался символ \"{\", встречено %s\n", l);
	else if (i == 7)  printf("Ожидался символ \"}\", встречено %s\n", l);
	else if (i == 8)  printf("Ожидался символ \"=\", встречено %s\n", l);
	else if (i == 9)  printf("Ожидался символ \";\", встречено %s\n", l);
	else if (i == 12) printf("Ожидался символ \"(\", встречено %s\n", l);
	else if (i == 13) printf("Ожидался символ \")\", встречено %s\n", l);
	else if (i == 14) printf("Ожидался тип данных int, встречено %s\n", l);
	else if (i == 16) printf("Ожидалась константа, встречено %s\n", l);
	else if (i == 17) printf("Лишний текст в конце программы.\n");

	else if (i == 19) printf("Повторное описание идентификатора %s\n", l);
	else if (i == 20) printf("Ожидался структурный тип у %s\n", l);
	else if (i == 21) printf("Лишний инициализатор %s\n", l);
	else if (i == 22) printf("Отсутствует описание идентификатора %s\n", l);
	else if (i == 23) printf("Ожидался тип данных int/double у %s\n", l);
	else if (i == 24) printf("Ожидалась структура у %s\n", l);
	else if (i == 25) printf("Отсутствует структурное поле %s\n", l);
	else if (i == 26) printf("Отсутствует описание структурного типа %s\n", l);
	else if (i == 27) printf("Использован неинициализированный идентификатор %s\n", l);
	else if (i == 28) printf("Целочисленная константа %s вне диапазона [%d, %d]\n", l, INT_MIN_VAL, INT_MAX_VAL);
	else if (i == 29) printf("Вещественная константа %s вне диапазона [%e, %e]\n", l, DOUBLE_MIN_VAL, DOUBLE_MIN_VAL);
	else if (i == 30) printf("Деление на 0 запрещено!\n");
	else if (i == 31) printf("Арифметическое переполнение!\n");
	exit(1);
}
int TScaner::Scaner(TypeLex l) { // программа сканера
	int i;
	for (i = 0; i < MaxLex; i++) l[i] = 0; //очистили поле лексемы
	IgnoreSymbol();
	i = 0;
	if (t[uk] == '\0'){ l[i] = '#';			   return TEnd; }
	if (t[uk] == '^') { l[i] = t[uk++]; pos++; return TXor; }
	if (t[uk] == ',') { l[i] = t[uk++]; pos++; return TZpt; }
	if (t[uk] == ';') { l[i] = t[uk++]; pos++; return TTZpt; }
	if (t[uk] == '(') { l[i] = t[uk++]; pos++; return TLS; }
	if (t[uk] == ')') { l[i] = t[uk++]; pos++; return TPS; }
	if (t[uk] == '{') { l[i] = t[uk++]; pos++; return TFLS; }
	if (t[uk] == '}') { l[i] = t[uk++]; pos++; return TFPS; }
	if (t[uk] == '*') { l[i] = t[uk++]; pos++; return TMult; }
	if (t[uk] == '/') { l[i] = t[uk++]; pos++; return TDiv; }
	if (t[uk] == '%') { l[i] = t[uk++]; pos++; return TMod; }
	if (t[uk] == '~') { l[i] = t[uk++]; pos++; return TNeg; }
	if (t[uk] == '&') { l[i] = t[uk++]; pos++; return TAnd; }
	if (t[uk] == '+') { l[i] = t[uk++]; pos++; return TPlus; }
	if (t[uk] == '-') { l[i] = t[uk++]; pos++; return TMinus; }
	if (t[uk] == '|') {
		l[i] = t[uk++];
		if (t[uk] == '|') { l[++i] = t[uk++]; pos+=2; return TOr; }
		PrintError(0, l);
		return TError;
	}
	if (t[uk] == '!') {
		l[i] = t[uk++];
		if (t[uk] == '=') { l[++i] = t[uk++]; pos+=2; return TNEQ; }
		PrintError(0, l);
		return TError;
	}
	if (t[uk] == '<') {
		l[i] = t[uk++]; pos++;
		if (t[uk] == '=') { l[++i] = t[uk++]; pos++; return TLE; }
		return TLT;
	}
	if (t[uk] == '>') {
		l[i] = t[uk++]; pos++;
		if (t[uk] == '=') { l[++i] = t[uk++]; pos++; return TGE; }
		return TGT;
	}
	if (t[uk] == '=') {
		l[i] = t[uk++]; pos++;
		if (t[uk] == '=') { l[++i] = t[uk++]; pos++; return TEQ; }
		return TSave;
	}
	int uk0 = uk;
	if (t[uk] >= 'a' && t[uk] <= 'z') {
		while ((t[uk] >= 'a' && t[uk] <= 'z') || (t[uk] >= '0' && t[uk] <= '9')) uk++;
		if (uk - uk0 >= MaxLex) {
			PrintError(1, 0);
			return TError;
		}
		pos += uk - uk0;
		for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
		for (int j = 0; j < CountKeys; j++)
			if (strcmp(l, KVP[j].lex) == 0) return KVP[j].key;
		return TIdent;
	}
	if (t[uk] >= '1' && t[uk] <= '9') {
		while (t[uk] >= '0' && t[uk] <= '9') uk++;
		if (t[uk] == 'E') {
			if (ScanE(uk0)) {
				pos += uk - uk0;
				for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
				return TCons17;
			}
			PrintError(4, 0);
			return TError;
		}
		if (t[uk] == '.') {
			if (ScanPtn(uk0)) {
				pos += uk - uk0;
				for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
				return TCons17;
			}
			PrintError(4, 0);
			return TError;
		}
		int len = uk - uk0;
		if (len < MaxLex) {
			pos += len;
			for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
			return TCons10;
		}
		PrintError(2, 0);
		return TError;
	}
	if (t[uk] == '.') {
		if (ScanPtn(uk0)) {
			pos += uk - uk0;
			for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
			return TCons17;
		}
		if (uk == uk0 + 1) {
			pos++;
			l[i] = t[uk0];
			return TPnt;
		}
		PrintError(4, 0);
		return TError;
	}
	if (t[uk] == '0') {
		uk++;
		if (t[uk] == 'X') {
			uk++;
			if ((t[uk] >= '0' && t[uk] <= '9') || (t[uk] >= 'A' && t[uk] <= 'F')) {
				while ((t[uk] >= '0' && t[uk] <= '9') || (t[uk] >= 'A' && t[uk] <= 'F')) uk++;
				int len = uk - uk0;
				if (len < MaxLex) {
					pos += len;
					for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
					return TCons16;
				}
			}
			PrintError(3, 0);
			return TError;
		}
		if (t[uk] == 'E') {
			if (ScanE(uk0)) {
				pos += uk - uk0;
				for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
				return TCons17;
			}
			PrintError(4, 0);
			return TError;
		}
		if (t[uk] == '.') {
			if (ScanPtn(uk0)) {
				pos += uk - uk0;
				for (uk0, i; uk0 < uk; uk0++, i++) l[i] = t[uk0];
				return TCons17;
			}
			PrintError(4, 0);
			return TError;
		}
		l[i] = t[uk0];
		pos += uk - uk0;
		return TCons10;
	}
	l[i] = t[uk++];
	PrintError(0, l);
	return TError;
}