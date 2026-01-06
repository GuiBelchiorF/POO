#pragma once
#include "Ferramenta.h"

class TesouraPoda : public Ferramenta {
public:
    TesouraPoda();
    virtual ~TesouraPoda() {}

    bool usar(Solo* solo) override;
    char getCharVisual() const override;
};