#include "Jardim.h"
#include "../Plantas/Cacto.h"
#include "../Plantas/Roseira.h"
#include "../Plantas/ErvaDaninha.h"
#include "../Plantas/PlantaExotica.h"
#include "../Ferramentas/Regador.h"
#include "../Ferramentas/PacoteAdubo.h"
#include "../Ferramentas/TesouraPoda.h"
#include "../Ferramentas/FerramentaZ.h"
#include "../Main/Settings.h"

#include <sstream>
#include <fstream>
#include <iostream>
#include <random>
#include <algorithm>
#include <vector>

Jardim::Jardim(int l, int c) : linhas(l), colunas(c) {
    grelha = new Solo[linhas * colunas];
    for(int i=0; i<Settings::N_FERRAMENTAS_INICIAIS; ++i) colocaFerramentaAleatoria();
}

Jardim::~Jardim() { delete[] grelha; }

int Jardim::getIndice(int l, int c) const { return l * colunas + c; }

void Jardim::colocaFerramentaAleatoria() {
    std::random_device rd; std::mt19937 gen(rd());
    std::uniform_int_distribution<> distL(0, linhas - 1);
    std::uniform_int_distribution<> distC(0, colunas - 1);
    std::uniform_int_distribution<> distTipo(0, 2);

    int idx = getIndice(distL(gen), distC(gen));
    Ferramenta* f = nullptr;
    int tipo = distTipo(gen);
    if(tipo == 0) f = new Regador();
    else if(tipo == 1) f = new PacoteAdubo();
    else f = new TesouraPoda();

    // Só coloca se não houver jardineiro lá (para não substituir ferramenta que ele acabou de largar)
    // Mas a lógica original era substituir. Mantemos simples.
    grelha[idx].setFerramenta(f);
}

std::vector<int> Jardim::getVizinhos(int idx) const {
    std::vector<int> v;
    int l = idx / colunas;
    int c = idx % colunas;
    int dl[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    for(int i=0; i<4; ++i) {
        int nl = l + dl[i];
        int nc = c + dc[i];
        if(nl >= 0 && nl < linhas && nc >= 0 && nc < colunas) v.push_back(getIndice(nl, nc));
    }
    return v;
}

void Jardim::avancaInstante(Jardineiro* jardineiro) {
    if(jardineiro->estaNoJardim()) {
        int idx = getIndice(jardineiro->getLinha(), jardineiro->getColuna());

        // 1. Usar ferramenta da mão
        Ferramenta* fMao = jardineiro->getFerramentaNaMao();
        if(fMao) fMao->usar(&grelha[idx]);

        // 2. Apanhar ferramenta (Backup: caso tenha nascido uma debaixo dele ou ele largou e quer pegar no mesmo turno)
        if(grelha[idx].temFerramenta()) {
            if(jardineiro->pegaFerramenta(grelha[idx].retiraFerramenta())) colocaFerramentaAleatoria();
        }
    }

    std::vector<int> indicesComPlanta;
    for(int i=0; i<linhas*colunas; ++i) if(grelha[i].temPlanta()) indicesComPlanta.push_back(i);

    for(int idx : indicesComPlanta) {
        if(!grelha[idx].temPlanta()) continue;
        Planta* p = grelha[idx].getPlanta();
        p->processa(&grelha[idx]);

        if(!p->estaViva()) grelha[idx].removePlanta();
        else if(p->querReproduzir()) {
            std::vector<int> vizinhos = getVizinhos(idx);
            std::random_device rd; std::mt19937 g(rd());
            std::shuffle(vizinhos.begin(), vizinhos.end(), g);
            for(int vIdx : vizinhos) {
                if(p->podeInvadir(&grelha[vIdx])) {
                    grelha[vIdx].setPlanta(p->reproduzir());
                    break;
                }
            }
        }
    }
}

bool Jardim::adicionaPlanta(int l, int c, const std::string& tipo) {
    if (l < 0 || l >= linhas || c < 0 || c >= colunas) return false;
    int idx = getIndice(l, c);
    if (grelha[idx].temPlanta()) return false;

    Planta* novaPlanta = nullptr;
    if (tipo == "c") novaPlanta = new Cacto();
    else if (tipo == "r") novaPlanta = new Roseira();
    else if (tipo == "e") novaPlanta = new ErvaDaninha();
    else if (tipo == "x") novaPlanta = new PlantaExotica();

    if (novaPlanta) { grelha[idx].setPlanta(novaPlanta); return true; }
    return false;
}

bool Jardim::colhePlanta(int l, int c) {
    int idx = getIndice(l,c);
    if(l >=0 && l < linhas && c>=0 && c < colunas && grelha[idx].temPlanta()) {
        grelha[idx].removePlanta();
        return true;
    }
    return false;
}

std::string Jardim::getRepresentacaoVisual() const {
    std::ostringstream oss;
    oss << "  "; for (int j = 0; j < colunas; ++j) oss << (char)('A' + j); oss << "\n";
    for (int i = 0; i < linhas; ++i) {
        oss << (char)('A' + i) << " ";
        for (int j = 0; j < colunas; ++j) oss << grelha[getIndice(i, j)].getCharVisual();
        oss << "\n";
    }
    return oss.str();
}

// === LÓGICA DE APANHAR FERRAMENTA AO MOVER ===
void Jardim::atualizaPosicaoJardineiro(Jardineiro* j, int lAnt, int cAnt) {
    // 1. Limpa posição antiga
    if(lAnt != -1 && lAnt < linhas && cAnt < colunas) {
        grelha[getIndice(lAnt, cAnt)].setJardineiro(false);
    }

    // 2. Define nova posição
    if(j->estaNoJardim()) {
        int idx = getIndice(j->getLinha(), j->getColuna());
        grelha[idx].setJardineiro(true);

        // CORREÇÃO: Verifica imediatamente se há ferramenta para apanhar
        if(grelha[idx].temFerramenta()) {
            // Tenta colocar na mochila
            Ferramenta* fChao = grelha[idx].retiraFerramenta();

            if(j->pegaFerramenta(fChao)) {
                // Se pegou com sucesso, nasce uma nova noutro sitio
                std::cout << ">> Jardineiro encontrou e guardou: " << fChao->getTipo() << "\n";
                colocaFerramentaAleatoria();
            } else {
                // Mochila cheia? Devolve ao chão
                std::cout << ">> Mochila cheia! Ferramenta ficou no chao.\n";
                grelha[idx].setFerramenta(fChao);
            }
        }
    }
}

std::string Jardim::getListaPlantas() const {
    std::ostringstream oss;
    bool encontrou = false;
    oss << "--- Lista de Plantas Vivas ---\n";
    for(int i=0; i < linhas * colunas; ++i) {
        if(grelha[i].temPlanta()) {
            int l = i / colunas; int c = i % colunas;
            oss << "Pos " << (char)('A' + l) << (char)('A' + c) << ": " << grelha[i].getPlanta()->getDescricao() << "\n";
            encontrou = true;
        }
    }
    if (!encontrou) oss << "  (Nenhuma planta encontrada)\n";
    return oss.str();
}

bool Jardim::salvaJardim(const std::string& nome, Jardineiro* j) {
    std::ofstream f(nome);
    if(!f.is_open()) return false;
    f << linhas << " " << colunas << "\n";
    f << j->getLinha() << " " << j->getColuna() << " " << j->estaNoJardim() << "\n";
    for(int i=0; i<linhas*colunas; ++i) {
        f << grelha[i].getAgua() << " " << grelha[i].getNutrientes() << " ";
        if(grelha[i].temPlanta()) f << grelha[i].getPlanta()->getCharVisual() << " "; else f << "- ";
        if(grelha[i].temFerramenta()) f << grelha[i].getFerramenta()->getCharVisual() << " "; else f << "- ";
        f << "\n";
    }
    f.close(); return true;
}

void Jardim::carregaEstado(std::ifstream& f) {
    for(int i=0; i < linhas * colunas; ++i) {
        int a, n;
        char charP, charF;
        f >> a >> n >> charP >> charF;

        grelha[i].retiraFerramenta();
        if(grelha[i].temPlanta()) grelha[i].removePlanta();

        int diffA = a - grelha[i].getAgua();
        if(diffA > 0) grelha[i].adicionaAgua(diffA); else grelha[i].retiraAgua(-diffA);

        int diffN = n - grelha[i].getNutrientes();
        if(diffN > 0) grelha[i].adicionaNutrientes(diffN); else grelha[i].retiraNutrientes(-diffN);

        Planta* p = nullptr;
        if(charP == 'c') p = new Cacto();
        else if(charP == 'r') p = new Roseira();
        else if(charP == 'e') p = new ErvaDaninha();
        else if(charP == 'x') p = new PlantaExotica();
        if(p) grelha[i].setPlanta(p);

        Ferramenta* ferr = nullptr;
        if(charF == 'g') ferr = new Regador();
        else if(charF == 'a') ferr = new PacoteAdubo();
        else if(charF == 't') ferr = new TesouraPoda();
        else if(charF == 'z') ferr = new FerramentaZ();
        if(ferr) grelha[i].setFerramenta(ferr);
    }
}