#pragma once
#include "Planta.h"

class Cacto : public Planta {
    int turnosComMuitaAgua;
    int turnosSemNutrientes;

public:
    Cacto();
    virtual ~Cacto() {}

    void processa(Solo* solo) override;

    bool querReproduzir() const override;
    Planta* reproduzir() override;

    char getCharVisual() const override;
};