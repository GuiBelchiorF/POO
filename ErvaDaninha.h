#pragma once
#include "Planta.h"

class ErvaDaninha : public Planta {
    int cooldownReproducao;

public:
    ErvaDaninha();
    virtual ~ErvaDaninha() {}

    void processa(Solo* solo) override;

    bool querReproduzir() const override;
    bool podeInvadir(Solo* alvo) const override; // invasão
    Planta* reproduzir() override;

    char getCharVisual() const override;
};