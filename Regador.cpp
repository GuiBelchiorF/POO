#include "Regador.h"
#include "../Main/Solo.h"     // Acesso aos métodos do Solo
#include "../Main/Settings.h" // Constantes
#include <iostream>
#include <sstream>

Regador::Regador() : Ferramenta("regador") {
    this->capacidade = Settings::CAPACIDADE_INICIAL_REGADOR;
}

bool Regador::usar(Solo* solo) {
    if (capacidade < 10) {
        return false; // Está vazio
    }

    // Aumenta 10 unidades de água no solo
    solo->adicionaAgua(10);
    capacidade -= 10;
    return true;
}

char Regador::getCharVisual() const {
    return 'g';
}

std::string Regador::getDescricao() const {
    std::ostringstream oss;
    oss << "Regador #" << getNumeroSerie() << " [" << capacidade << " agua]";
    return oss.str();
}