#include "PacoteAdubo.h"
#include "../Main/Solo.h"
#include "../Main/Settings.h"
#include <sstream>

PacoteAdubo::PacoteAdubo() : Ferramenta("adubo") {
    this->quantidade = Settings::QTD_INICIAL_ADUBO;
}

bool PacoteAdubo::usar(Solo* solo) {
    if (quantidade < 10) {
        return false; // Acabou o adubo
    }

    // Regra: Aumenta 10 unidades de nutrientes
    solo->adicionaNutrientes(10);
    quantidade -= 10;
    return true;
}

char PacoteAdubo::getCharVisual() const {
    return 'a';
}

std::string PacoteAdubo::getDescricao() const {
    std::ostringstream oss;
    oss << "Adubo #" << getNumeroSerie() << " [" << quantidade << " nutr]";
    return oss.str();
}