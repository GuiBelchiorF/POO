#include "Planta.h"
#include "../Main/Solo.h"
#include <sstream>

Planta::Planta(const std::string& esp, int a, int n)
    : especie(esp), agua(a), nutrientes(n), idade(0), viva(true) {
}

Planta::~Planta() {}

bool Planta::estaViva() const { return viva; }
void Planta::mata() { viva = false; }
std::string Planta::getEspecie() const { return especie; }
int Planta::getAgua() const { return agua; }
int Planta::getNutrientes() const { return nutrientes; }
int Planta::getIdade() const { return idade; }

bool Planta::podeInvadir(Solo* alvo) const {
    // Por defeito, plantas não invadem solos ocupados
    return !alvo->temPlanta();
}

std::string Planta::getDescricao() const {
    std::ostringstream oss;
    oss << especie << " (A:" << agua << " N:" << nutrientes << " Id:" << idade << ")";
    return oss.str();
}

void Planta::consomeAgua(Solo* solo, int qtd) {
    if (!solo) return;
    int disp = solo->getAgua();
    int real = (disp >= qtd) ? qtd : disp;
    solo->retiraAgua(real);
    this->agua += real;
}

void Planta::consomeNutrientes(Solo* solo, int qtd) {
    if (!solo) return;
    int disp = solo->getNutrientes();
    int real = (disp >= qtd) ? qtd : disp;
    solo->retiraNutrientes(real);
    this->nutrientes += real;
}