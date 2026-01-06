#pragma once
#include "Ferramenta.h"

class FerramentaZ : public Ferramenta {
private:
    int durabilidade; // ex: 30 instantes de uso

public:
    FerramentaZ();
    virtual ~FerramentaZ() {}

    bool usar(Solo* solo) override;

    char getCharVisual() const override;
    std::string getDescricao() const override;
};