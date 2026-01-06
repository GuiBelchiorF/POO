#pragma once
#include "../Plantas/Planta.h"
#include "../Ferramentas/Ferramenta.h"

class Solo {
    int agua;
    int nutrientes;

    Planta* planta;
    Ferramenta* ferramenta;
    bool jardineiroAqui;

public:
    Solo();
    ~Solo();

    // Gestão de Planta
    void setPlanta(Planta* p);
    Planta* getPlanta();
    bool temPlanta() const;
    void removePlanta(); // Apenas remove o ponteiro sem apagar a memória para colheitas ou apaga se for morte

    // Gestão de Ferramenta
    void setFerramenta(Ferramenta* f);
    Ferramenta* getFerramenta();
    bool temFerramenta() const;
    Ferramenta* retiraFerramenta(); // Remove do solo e devolve o ponteiro

    // Gestão de Recursos
    void adicionaAgua(int qtd);
    void retiraAgua(int qtd);
    void adicionaNutrientes(int qtd);
    void retiraNutrientes(int qtd);
    int getAgua() const;
    int getNutrientes() const;

    // Visualização e Jardineiro
    void setJardineiro(bool presente);
    char getCharVisual() const;

    // Info detalhada para comando "lsolo"
    std::string getDescricao() const;
};