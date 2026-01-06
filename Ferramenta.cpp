#include "Ferramenta.h"
#include <sstream>

int Ferramenta::proximoNumeroSerie = 1;

Ferramenta::Ferramenta(const std::string& t) : tipo(t) {
    this->numeroSerie = proximoNumeroSerie;
    proximoNumeroSerie++;
}

int Ferramenta::getNumeroSerie() const {
    return numeroSerie;
}

int Ferramenta::getId() const {
    return numeroSerie;
}

std::string Ferramenta::getTipo() const {
    return tipo;
}

std::string Ferramenta::getDescricao() const {
    std::ostringstream oss;
    oss << tipo << " #" << numeroSerie;
    return oss.str();
}