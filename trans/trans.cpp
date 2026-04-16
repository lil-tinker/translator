#include "Diagram.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char* argv[]) {
    system("chcp 1251");
    TScaner* sc = new TScaner("test.txt"); // input.txt // test.txt
    TDiagram* dg = new TDiagram(sc);
    dg->P();
    delete sc;
    delete dg;
    return 0;
}