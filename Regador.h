#pragma once
#include "Ferramenta.h"

class Regador : public Ferramenta {
private:
    int capacidade; // Capacidade de água

public:
    Regador();
    virtual ~Regador() {}

    bool usar(Solo* solo) override;
    char getCharVisual() const override;
    std::string getDescricao() const override;
};