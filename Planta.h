#pragma once
#include <string>
#include <iostream>

class Solo;

class Planta {
protected:
    std::string especie;
    int agua;
    int nutrientes;
    int idade;
    bool viva;

public:
    Planta(const std::string& especie, int a, int n);
    virtual ~Planta();

    virtual void processa(Solo* solo) = 0;

    // Verifica se tem condições para se reproduzir
    virtual bool querReproduzir() const = 0;

    // Verifica se pode nascer neste solo
    virtual bool podeInvadir(Solo* alvo) const;

    // Cria a nova planta filha e ajusta os recursos da mãe
    virtual Planta* reproduzir() = 0;


    bool estaViva() const;
    void mata();
    std::string getEspecie() const;
    int getAgua() const;
    int getNutrientes() const;
    int getIdade() const;

    virtual char getCharVisual() const = 0;
    virtual std::string getDescricao() const;

    void consomeAgua(Solo* solo, int qtd);
    void consomeNutrientes(Solo* solo, int qtd);
};