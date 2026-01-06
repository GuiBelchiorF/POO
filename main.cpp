#include <iostream>
#include <string>
#include "Main/Simulador.h"

int main() {
    Simulador meuSimulador;
    std::string linha;

    std::cout << "Bem-vindo ao Simulador de Jardim POO!\n";

    while (true) {
        std::cout << "Comando: ";
        if (!std::getline(std::cin, linha)) break;
        if (linha == "fim") break;
        if (!linha.empty()) {
            meuSimulador.executaComando(linha);
        }
    }
    return 0;
}