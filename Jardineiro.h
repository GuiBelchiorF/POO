#pragma once
#include "../Ferramentas/Ferramenta.h"
#include <vector>
#include <string>

class Jardineiro {
    int posLin, posCol;
    bool noJardim;

    // Contadores para regras de turno
    int movimentosTurno;
    int plantasTurno;
    int colheitasTurno;

    std::vector<Ferramenta*> mochila;
    Ferramenta* ferramentaNaMao;

public:
    Jardineiro();
    ~Jardineiro();

    // Getters
    int getLinha() const;
    int getColuna() const;
    bool estaNoJardim() const;
    Ferramenta* getFerramentaNaMao();

    // Ações de Movimento
    void entra(int l, int c);
    void sai();
    bool podeMover() const;
    void registaMovimento();
    void setPosicao(int l, int c);

    // Ações de Inventário
    bool pegaFerramenta(Ferramenta* f); // Pega do chão
    Ferramenta* largaFerramenta(); // Larga no chão
    bool equipaFerramenta(int numSerie); // Da mochila para a mão
    void desequipaFerramenta(); // Da mão para a mochila
    void compra(const std::string& tipo);
    std::string listaFerramentas() const;

    // Ações no Jardim
    bool podePlantar() const;
    void registaPlantacao();
    bool podeColher() const;
    void registaColheita();

    // Gestão de Turno
    void resetTurno(); // Chama a cada avancaInstante
};