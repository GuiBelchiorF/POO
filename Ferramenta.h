#pragma once
#include <string>

class Solo;

class Ferramenta {
protected:
    int numeroSerie;
    std::string tipo;
    static int proximoNumeroSerie;

public:
    Ferramenta(const std::string& tipo);
    virtual ~Ferramenta() {}


    // Retorna true se a ferramenta foi usada com sucesso
    virtual bool usar(Solo* solo) = 0;

    virtual char getCharVisual() const = 0;

    // Devolve uma string com info da ferramenta (ex: "Regador (150)")
    virtual std::string getDescricao() const;

    int getNumeroSerie() const;
    std::string getTipo() const;
    int getId() const; // Alias para numeroSerie
};