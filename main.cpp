#include "minirede.h"
#include <iostream>

int main() {
    MiniRede rede;
    inicializarMiniRede(rede);
    processarComandos(rede, std::cin, std::cout);
    liberarMiniRede(rede);
    return 0;
}