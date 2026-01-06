#include "Roseira.h"
#include "../Main/Settings.h"
#include "../Main/Solo.h"

Roseira::Roseira() : Planta("Roseira", Settings::ROSEIRA_AGUA_INICIAL, Settings::ROSEIRA_NUTR_INICIAL) {}

void Roseira::processa(Solo* solo) {
    if (!viva) return;
    idade++;
    // Metabolismo
    this->agua -= 4;
    this->nutrientes -= 4;
    // Absorção
    consomeAgua(solo, 5);
    consomeNutrientes(solo, 8);
    // Morte
    if (this->agua <= 0 || this->nutrientes <= 0 || this->nutrientes >= 200) {
        mata();
        solo->adicionaAgua(this->agua / 2);
        solo->adicionaNutrientes(this->nutrientes / 2);
    }
}

bool Roseira::querReproduzir() const {
    return (nutrientes > 100);
}

Planta* Roseira::reproduzir() {
    // A nova começa com 25 nutr e metade da agua da original.
    // Original fica com 100 nutr e metade da agua.

    Roseira* filho = new Roseira();

    int metadeAgua = this->agua / 2;

    // Configura filho
    filho->agua = metadeAgua;
    filho->nutrientes = 25;

    // Configura pai
    this->agua = metadeAgua;
    this->nutrientes = 100;

    return filho;
}

char Roseira::getCharVisual() const { return 'r'; }