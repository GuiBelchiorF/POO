#include "PlantaExotica.h"
#include "../Main/Solo.h"

PlantaExotica::PlantaExotica() : Planta("Rododendro", 50, 50) {}

void PlantaExotica::processa(Solo* solo) {
    if (!viva) return;
    idade++;
    int aguaSolo = solo->getAgua();
    if (aguaSolo > 60) { consomeAgua(solo, 20); consomeNutrientes(solo, 2); }
    else if (aguaSolo < 20) { this->agua -= 10; }
    else { consomeAgua(solo, 5); consomeNutrientes(solo, 1); }

    this->agua -= 2; this->nutrientes -= 1;

    if (this->agua <= 0 || this->nutrientes <= 0) {
        mata();
        solo->retiraNutrientes(solo->getNutrientes()); // Toxica
    }
}

bool PlantaExotica::querReproduzir() const {
    return (nutrientes > 80 && agua > 80);
}

Planta* PlantaExotica::reproduzir() {
    PlantaExotica* filho = new PlantaExotica();
    // Divisão Simples
    this->agua /= 2; this->nutrientes /= 2;
    filho->consomeAgua(nullptr, this->agua); // Truque para setar valor
    return filho;
}

char PlantaExotica::getCharVisual() const { return 'x'; }