#include "Cacto.h"
#include "../Main/Settings.h"
#include "../Main/Solo.h"

Cacto::Cacto() : Planta("Cacto", 0, 0), turnosComMuitaAgua(0), turnosSemNutrientes(0) {}

void Cacto::processa(Solo* solo) {
    if (!viva) return;
    idade++;
    // Absorção
    int aAbs = (int)(solo->getAgua() * 0.25);
    consomeAgua(solo, aAbs);
    consomeNutrientes(solo, 5);

    // Morte
    if (solo->getAgua() > 100) turnosComMuitaAgua++;
    else turnosComMuitaAgua = 0;

    if (solo->getNutrientes() == 0) turnosSemNutrientes++;
    else turnosSemNutrientes = 0;

    if (turnosComMuitaAgua >= Settings::CACTO_AGUA_A_MAIS_MORTE ||
        turnosSemNutrientes >= Settings::CACTO_NUTR_ZERO_MORTE) {
        mata();
        solo->adicionaNutrientes(this->nutrientes);
        }
}

bool Cacto::querReproduzir() const {
    return (nutrientes > 100 && agua > 50);
}

Planta* Cacto::reproduzir() {
    // Divide agua e nutrientes em partes iguais com o filho
    Cacto* filho = new Cacto();


    int metadeAgua = this->agua / 2;
    int metadeNutr = this->nutrientes / 2;

    this->agua = metadeAgua;
    this->nutrientes = metadeNutr;


    filho->agua = metadeAgua;
    filho->nutrientes = metadeNutr;

    return filho;
}

char Cacto::getCharVisual() const { return 'c'; }