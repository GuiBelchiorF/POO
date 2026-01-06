#include "TesouraPoda.h"
#include "../Main/Solo.h"
#include "../Plantas/Planta.h"
#include <iostream>

TesouraPoda::TesouraPoda() : Ferramenta("tesoura") {}

bool TesouraPoda::usar(Solo* solo) {
    // Regra: Elimina plantas "feias" (Ervas Daninhas)
    if (!solo->temPlanta()) {
        return false;
    }

    Planta* p = solo->getPlanta();

    // Vê se a especie é Erva Daninha
    if (p->getEspecie() == "Erva Daninha" || p->getEspecie() == "ErvaDaninha") {
        solo->removePlanta(); // Se for elimina a planta
        return true;
    }

    return false; // Não corta plantas bonitas ou neutras
}

char TesouraPoda::getCharVisual() const {
    return 't';
}
