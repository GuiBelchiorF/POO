#include "Solo.h"
#include <random>
#include <sstream>
#include "../Main/Settings.h"

Solo::Solo() : planta(nullptr), ferramenta(nullptr), jardineiroAqui(false) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distAgua(Settings::AGUA_INICIAL_MIN, Settings::AGUA_INICIAL_MAX);
    std::uniform_int_distribution<> distNutr(Settings::NUTR_INICIAL_MIN, Settings::NUTR_INICIAL_MAX);
    this->agua = distAgua(gen);
    this->nutrientes = distNutr(gen);
}

Solo::~Solo() {
    delete planta;
    delete ferramenta;
}

void Solo::setPlanta(Planta* p) {
    if (this->planta != nullptr) {
        delete this->planta; // Substitui se já houver
    }
    this->planta = p;
}

Planta* Solo::getPlanta() { return planta; }

bool Solo::temPlanta() const { return planta != nullptr; }

void Solo::removePlanta() {
    // Assumimos que setPlanta(nullptr) é usado para limpar.
    if(planta) {
        delete planta;
        planta = nullptr;
    }
}

void Solo::setFerramenta(Ferramenta* f) {
    // Se já houver ferramenta, a nova substitui (ou não, depende da regra, assumimos substituição ou empilhamento não existe no solo)
    if(this->ferramenta != nullptr && f != nullptr) {
        delete this->ferramenta;
    }
    this->ferramenta = f;
}

Ferramenta* Solo::getFerramenta() { return ferramenta; }
bool Solo::temFerramenta() const { return ferramenta != nullptr; }

Ferramenta* Solo::retiraFerramenta() {
    Ferramenta* aux = ferramenta;
    ferramenta = nullptr;
    return aux;
}

void Solo::adicionaAgua(int qtd) { agua += qtd; }
void Solo::retiraAgua(int qtd) {
    agua -= qtd;
    if(agua < 0) agua = 0;
}

void Solo::adicionaNutrientes(int qtd) { nutrientes += qtd; }
void Solo::retiraNutrientes(int qtd) {
    nutrientes -= qtd;
    if(nutrientes < 0) nutrientes = 0;
}
int Solo::getAgua() const { return agua; }
int Solo::getNutrientes() const { return nutrientes; }

void Solo::setJardineiro(bool presente) { jardineiroAqui = presente; }

char Solo::getCharVisual() const {
    if (jardineiroAqui) return '*';
    if (planta != nullptr) return planta->getCharVisual();
    if (ferramenta != nullptr) return ferramenta->getCharVisual();
    return '_';
}

std::string Solo::getDescricao() const {
    std::ostringstream oss;
    oss << "Agua: " << agua << " Nutr: " << nutrientes;
    if(planta) oss << " [Planta: " << planta->getCharVisual() << "]"; // Assumindo método
    if(ferramenta) oss << " [Ferr: " << ferramenta->getCharVisual() << "]";
    return oss.str();
}