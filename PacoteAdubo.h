#pragma once
#include "Ferramenta.h"

class PacoteAdubo : public Ferramenta {
private:
    int quantidade;

public:
    PacoteAdubo();
    virtual ~PacoteAdubo() {}

    bool usar(Solo* solo) override;
    char getCharVisual() const override;
    std::string getDescricao() const override;
};
