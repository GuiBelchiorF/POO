#pragma once
#include "Jardim.h"
#include "Jardineiro.h"
#include <string>
#include <sstream>

class Simulador {
    Jardim* jardim;
    Jardineiro* jardineiro;
    int instanteAtual;

public:
    Simulador();
    ~Simulador();
    void executaComando(const std::string& linha);

private:
    // Comandos
    void cmdJardim(std::istringstream& iss);
    void cmdAvanca(std::istringstream& iss);
    void cmdPlanta(std::istringstream& iss);
    void cmdColhe(std::istringstream& iss);
    void cmdCompra(std::istringstream& iss);
    void cmdPega(std::istringstream& iss);
    void cmdLarga(std::istringstream& iss);
    void cmdEntra(std::istringstream& iss);
    void cmdSai(std::istringstream& iss);
    void cmdMove(const std::string& direcao, std::istringstream& iss);
    void cmdLplantas(std::istringstream& iss);
    void cmdLferr(std::istringstream& iss);
    void cmdGrava(std::istringstream& iss);
    void cmdRecupera(std::istringstream& iss);
    void cmdExecuta(std::istringstream& iss);
    void cmdAjuda();
};