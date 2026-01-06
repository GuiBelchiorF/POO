#pragma once
#include "Solo.h"
#include "Jardineiro.h"
#include <string>
#include <vector>

class Jardim {
    int linhas;
    int colunas;
    Solo* grelha;

    int getIndice(int l, int c) const;
    void colocaFerramentaAleatoria();


    std::vector<int> getVizinhos(int indice) const;

public:
    Jardim(int l, int c);
    ~Jardim();

    std::string getRepresentacaoVisual() const;
    std::string getInfoSolo(int l, int c) const;
    std::string getListaPlantas() const;

    void avancaInstante(Jardineiro* jardineiro);

    bool adicionaPlanta(int l, int c, const std::string& tipo);
    bool colhePlanta(int l, int c);
    void atualizaPosicaoJardineiro(Jardineiro* j, int lAnt, int cAnt);

    int getLinhas() const { return linhas; }
    int getColunas() const { return colunas; }
    bool salvaJardim(const std::string& nomeFicheiro, Jardineiro* j);

    void carregaEstado(std::ifstream& f);
};