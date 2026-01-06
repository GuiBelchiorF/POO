#include "Jardineiro.h"
#include "../Main/Settings.h"
#include "../Ferramentas/Regador.h"
#include "../Ferramentas/PacoteAdubo.h"
#include "../Ferramentas/TesouraPoda.h"
#include "../Ferramentas/FerramentaZ.h"
#include <sstream>

Jardineiro::Jardineiro()
    : posLin(-1), posCol(-1), noJardim(false), ferramentaNaMao(nullptr),
      movimentosTurno(0), plantasTurno(0), colheitasTurno(0) {
}

Jardineiro::~Jardineiro() {
    for (auto f : mochila) delete f;
    delete ferramentaNaMao;
}

int Jardineiro::getLinha() const { return posLin; }
int Jardineiro::getColuna() const { return posCol; }
bool Jardineiro::estaNoJardim() const { return noJardim; }
Ferramenta* Jardineiro::getFerramentaNaMao() { return ferramentaNaMao; }

void Jardineiro::entra(int l, int c) {
    posLin = l;
    posCol = c;
    noJardim = true;
}

void Jardineiro::sai() {
    noJardim = false;
}

bool Jardineiro::podeMover() const {
    return movimentosTurno < Settings::JARDINEIRO_LIMITE_MOVIMENTO;
}

void Jardineiro::registaMovimento() {
    movimentosTurno++;
}

void Jardineiro::setPosicao(int l, int c) {
    posLin = l;
    posCol = c;
}

bool Jardineiro::pegaFerramenta(Ferramenta* f) {
    if (!f) return false;
    mochila.push_back(f);
    return true;
}

Ferramenta* Jardineiro::largaFerramenta() {
    if (!ferramentaNaMao) return nullptr;
    Ferramenta* aux = ferramentaNaMao;
    ferramentaNaMao = nullptr;
    return aux;
}

bool Jardineiro::equipaFerramenta(int numSerie) {
    // Se tiver uma na mão, guarda na mochila primeiro
    if (ferramentaNaMao != nullptr) {
        mochila.push_back(ferramentaNaMao);
        ferramentaNaMao = nullptr;
    }

    // Procura na mochila
    for (auto it = mochila.begin(); it != mochila.end(); ++it) {
        if ((*it)->getId() == numSerie) {
            ferramentaNaMao = *it;
            mochila.erase(it);
            return true;
        }
    }
    return false;
}

void Jardineiro::desequipaFerramenta() {
    if(ferramentaNaMao) {
        mochila.push_back(ferramentaNaMao);
        ferramentaNaMao = nullptr;
    }
}

void Jardineiro::compra(const std::string& tipo) {
    Ferramenta* nf = nullptr;
    if (tipo == "g") nf = new Regador();
    else if (tipo == "a") nf = new PacoteAdubo();
    else if (tipo == "t") nf = new TesouraPoda();
    else if (tipo == "z") nf = new FerramentaZ();

    if (nf) mochila.push_back(nf);
}

std::string Jardineiro::listaFerramentas() const {
    std::ostringstream oss;
    if(ferramentaNaMao)
        oss << "MAO: " << ferramentaNaMao->getDescricao() << "\n";

    oss << "MOCHILA:\n";
    for(const auto& f : mochila) {
        oss << f->getDescricao() << "\n";
    }
    return oss.str();
}

bool Jardineiro::podePlantar() const {
    return plantasTurno < Settings::JARDINEIRO_LIMITE_PLANTA;
}
void Jardineiro::registaPlantacao() { plantasTurno++; }

bool Jardineiro::podeColher() const {
    return colheitasTurno < Settings::JARDINEIRO_LIMITE_COLHEITA;
}
void Jardineiro::registaColheita() { colheitasTurno++; }

void Jardineiro::resetTurno() {
    movimentosTurno = 0;
    plantasTurno = 0;
    colheitasTurno = 0;
}