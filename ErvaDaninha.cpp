#include "ErvaDaninha.h"
#include "../Main/Settings.h"
#include "../Main/Solo.h"

ErvaDaninha::ErvaDaninha()
    : Planta("Erva Daninha", Settings::ERVA_AGUA_INICIAL, Settings::ERVA_NUTR_INICIAL),
      cooldownReproducao(0) {}

void ErvaDaninha::processa(Solo* solo) {
    if (!viva) return;
    idade++;
    if (cooldownReproducao > 0) cooldownReproducao--;

    consomeAgua(solo, 1);
    consomeNutrientes(solo, 1);

    if (idade >= Settings::ERVA_VIDA_MAX) {
        mata();
    }
}

bool ErvaDaninha::querReproduzir() const {
    return (nutrientes > 30 && cooldownReproducao == 0);
}

bool ErvaDaninha::podeInvadir(Solo* alvo) const {
    // Erva Daninha invade tudo (Mata o que lá estiver)
    return true;
}

Planta* ErvaDaninha::reproduzir() {
    // a nova fica com 5 agua/5 nutr Inicial não perde nada.
    ErvaDaninha* filho = new ErvaDaninha();

    this->cooldownReproducao = Settings::ERVA_COOLDOWN_REPRODUCAO;

    return filho;
}

char ErvaDaninha::getCharVisual() const { return 'e'; }