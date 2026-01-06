#pragma once
#include "Planta.h"

class Roseira : public Planta {
public:
    Roseira();
    virtual ~Roseira() {}

    void processa(Solo* solo) override;

    bool querReproduzir() const override;
    Planta* reproduzir() override;

    char getCharVisual() const override;
};