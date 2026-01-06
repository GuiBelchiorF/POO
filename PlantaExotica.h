#pragma once
#include "Planta.h"

class PlantaExotica : public Planta {
public:
    PlantaExotica();
    virtual ~PlantaExotica() {}

    void processa(Solo* solo) override;
    bool querReproduzir() const override;
    Planta* reproduzir() override;
    char getCharVisual() const override;
};