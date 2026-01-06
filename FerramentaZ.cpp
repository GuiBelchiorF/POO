#include "FerramentaZ.h"
#include "../Main/Solo.h"
#include "../Plantas/Planta.h"
#include <sstream>

// Construtor
FerramentaZ::FerramentaZ()
    : Ferramenta("catalisador"), durabilidade(30) {
}

// Ação da ferramenta: Avança o tempo da planta duas vezes
bool FerramentaZ::usar(Solo* solo) {
    if (durabilidade <= 0) {
        return false; // Ferramenta gasta
    }

    // Se houver planta, "acelera" o tempo para ela
    if (solo->temPlanta()) {
        Planta* p = solo->getPlanta();

        // Chamamos o processa() extra. O avancaInstante do Jardim chamará o outro.
        p->processa(solo);

        durabilidade--;
        return true;
    }

    return false; // Não fez nada (não havia planta)
}

char FerramentaZ::getCharVisual() const {
    return 'z';
}

std::string FerramentaZ::getDescricao() const {
    std::ostringstream oss;
    oss << "FerramentaZ #" << getNumeroSerie() << " [" << durabilidade << " turnos]";
    return oss.str();
}