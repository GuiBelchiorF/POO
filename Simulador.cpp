#include "Simulador.h"
#include "../Main/Settings.h"
#include <iostream>
#include <fstream>

Simulador::Simulador() : jardim(nullptr), jardineiro(new Jardineiro()), instanteAtual(0) {}

Simulador::~Simulador() {
    delete jardim;
    delete jardineiro;
}

void Simulador::executaComando(const std::string& linha) {
    std::istringstream iss(linha);
    std::string prim;

    // Tenta ler a primeira palavra
    if (!(iss >> prim)) return;

    // Se o jardim não existe, bloqueia comandos (exceto os de sistema)
    if (!jardim && prim != "jardim" && prim != "executa" && prim != "recupera" && prim != "fim" && prim != "ajuda") {
        std::cout << "[AVISO] Cria o jardim primeiro (comando: jardim <l> <c>) ou digite 'ajuda'.\n";
        return;
    }

    bool comandoVisual = true; // Controla se mostramos o jardim no final

    if (prim == "jardim") cmdJardim(iss);
    else if (prim == "avanca") cmdAvanca(iss);
    else if (prim == "planta") cmdPlanta(iss);
    else if (prim == "colhe") cmdColhe(iss);
    else if (prim == "compra") cmdCompra(iss);
    else if (prim == "pega") cmdPega(iss);
    else if (prim == "larga") cmdLarga(iss);
    else if (prim == "entra") cmdEntra(iss);
    else if (prim == "sai") cmdSai(iss);
    else if (prim == "e" || prim == "d" || prim == "c" || prim == "b") cmdMove(prim, iss);
    else if (prim == "lplantas") { cmdLplantas(iss); comandoVisual = false; }
    else if (prim == "lferr") { cmdLferr(iss); comandoVisual = false; }
    else if (prim == "grava") { cmdGrava(iss); comandoVisual = false; }
    else if (prim == "recupera") cmdRecupera(iss);
    else if (prim == "executa") cmdExecuta(iss);
    else if (prim == "ajuda") {
        cmdAjuda();
        comandoVisual = false;
    }
    // -----------------------------------------------------

    else {
        std::cout << "[ERRO] Comando '" << prim << "' desconhecido.\n";
        cmdAjuda(); // Mostra ajuda automaticamente se errar
        comandoVisual = false;
    }

    // Mostra o jardim após alteracoes no estado visual
    if (jardim && comandoVisual) {
        std::cout << jardim->getRepresentacaoVisual();
    }
}

void Simulador::cmdJardim(std::istringstream& iss) {
    int l, c;
    if (iss >> l >> c) {
        if(l > 26 || c > 26) { std::cout << "[ERRO] Max 26x26.\n"; return; }
        delete jardim;
        jardim = new Jardim(l, c);
        // Reset jardineiro
        delete jardineiro;
        jardineiro = new Jardineiro();
        instanteAtual = 0;
        std::cout << "Jardim criado.\n";
    }
}

void Simulador::cmdAvanca(std::istringstream& iss) {
    int n = 1;
    iss >> n;
    for(int i=0; i<n; ++i) {
        jardim->avancaInstante(jardineiro);
        jardineiro->resetTurno(); // Reset ações por turno
        instanteAtual++;
    }
    std::cout << "Avancou " << n << " instantes.\n";
}

void Simulador::cmdPlanta(std::istringstream& iss) {
    char lCh, cCh;
    std::string tipo;
    if (iss >> lCh >> cCh >> tipo) {
        if (!jardineiro->podePlantar()) {
            std::cout << "[ERRO] Limite de plantacao atingido neste turno.\n";
            return;
        }
        // Verifica alcance? Enunciado diz "na posição do jardim l,c",
        // mas noutra parte diz que jardineiro atua onde está.
        // Geralmente assume-se que planta onde está ou à distância?
        // O comando pede coordenadas explicitamente: planta l c tipo.
        // Vamos assumir alcance global como no enunciado "pode ser colhida mesmo que nao esteja perto".

        if (jardim->adicionaPlanta(lCh - 'a', cCh - 'a', tipo)) {
            jardineiro->registaPlantacao();
            std::cout << "Plantado.\n";
        } else {
            std::cout << "[ERRO] Posicao ocupada ou invalida.\n";
        }
    }
}

void Simulador::cmdColhe(std::istringstream& iss) {
    char lCh, cCh;
    if(iss >> lCh >> cCh) {
        if(!jardineiro->podeColher()) {
            std::cout << "[ERRO] Limite de colheita atingido.\n";
            return;
        }
        if(jardim->colhePlanta(lCh-'a', cCh-'a')) {
            jardineiro->registaColheita();
            std::cout << "Colhido.\n";
        } else {
            std::cout << "[ERRO] Nao ha planta ai.\n";
        }
    }
}

void Simulador::cmdCompra(std::istringstream& iss) {
    std::string tipo;
    if(iss >> tipo) jardineiro->compra(tipo);
}

void Simulador::cmdPega(std::istringstream& iss) {
    int id;
    if(iss >> id) {
        if(jardineiro->equipaFerramenta(id)) std::cout << "Ferramenta na mao.\n";
        else std::cout << "[ERRO] Ferramenta nao encontrada na mochila.\n";
    }
}

void Simulador::cmdLarga(std::istringstream& iss) {
    jardineiro->desequipaFerramenta();
    std::cout << "Ferramenta guardada na mochila.\n";
}

void Simulador::cmdEntra(std::istringstream& iss) {
    char l, c;
    if(iss >> l >> c) {
        //  Só entra uma vez por turno. Validar aqui se quisermos ser estritos.
        int lAnt = jardineiro->getLinha();
        int cAnt = jardineiro->getColuna();

        jardineiro->entra(l-'a', c-'a');
        jardim->atualizaPosicaoJardineiro(jardineiro, lAnt, cAnt);
    }
}

void Simulador::cmdSai(std::istringstream& iss) {
    int lAnt = jardineiro->getLinha();
    int cAnt = jardineiro->getColuna();
    jardineiro->sai();
    jardim->atualizaPosicaoJardineiro(jardineiro, lAnt, cAnt);
}

void Simulador::cmdMove(const std::string& dir, std::istringstream& iss) {
    if(!jardineiro->estaNoJardim()) {
        std::cout << "[ERRO] Jardineiro fora do jardim.\n";
        return;
    }
    if(!jardineiro->podeMover()) {
        std::cout << "[ERRO] Cansado. Avance o tempo.\n";
        return;
    }

    int dl=0, dc=0;
    if(dir=="c") dl=-1; else if(dir=="b") dl=1;
    else if(dir=="e") dc=-1; else if(dir=="d") dc=1;

    int lAnt = jardineiro->getLinha();
    int cAnt = jardineiro->getColuna();
    int lNov = lAnt + dl;
    int cNov = cAnt + dc;

    // Verificar limites do jardim
    if(lNov >= 0 && lNov < jardim->getLinhas() && cNov >= 0 && cNov < jardim->getColunas()) {
        jardineiro->setPosicao(lNov, cNov);
        jardineiro->registaMovimento();
        jardim->atualizaPosicaoJardineiro(jardineiro, lAnt, cAnt);
    } else {
        std::cout << "[ERRO] Limite do jardim.\n";
    }
}

void Simulador::cmdLplantas(std::istringstream& iss) {
    if(jardim) std::cout << jardim->getListaPlantas();
}

void Simulador::cmdLferr(std::istringstream& iss) {
    std::cout << jardineiro->listaFerramentas();
}

void Simulador::cmdGrava(std::istringstream& iss) {
    std::string nome;
    if(iss >> nome) {
        if(jardim->salvaJardim(nome + ".txt", jardineiro))
            std::cout << "Gravado.\n";
        else
            std::cout << "Erro ao gravar.\n";
    }
}

void Simulador::cmdRecupera(std::istringstream& iss) {
    std::string nome;
    if (iss >> nome) {
        std::ifstream f(nome + ".txt");
        if (!f.is_open()) {
            std::cout << "[ERRO] Ficheiro " << nome << ".txt nao encontrado.\n";
            return;
        }

        int l, c;
        // Lê dimensões
        if (!(f >> l >> c)) { std::cout << "Erro formato.\n"; return; }

        // Recria Jardim e Jardineiro
        delete jardim;
        jardim = new Jardim(l, c);

        delete jardineiro;
        jardineiro = new Jardineiro();

        // Lê estado do Jardineiro
        int jL, jC;
        bool jNoJardim;
        f >> jL >> jC >> jNoJardim;

        if(jNoJardim) {
            jardineiro->entra(jL, jC);
            jardim->atualizaPosicaoJardineiro(jardineiro, -1, -1);
        } else {
            jardineiro->setPosicao(jL, jC); // Mantém coordenadas
        }

        // Carrega a Grelha
        jardim->carregaEstado(f);

        f.close();
        std::cout << "Simulacao recuperada de " << nome << ".txt\n";
    } else {
        std::cout << "Sintaxe: recupera <nome>\n";
    }
}

void Simulador::cmdExecuta(std::istringstream& iss) {
    std::string nome;
    if(iss >> nome) {
        std::ifstream f(nome);
        if(!f.is_open()) { std::cout << "Ficheiro nao encontrado.\n"; return; }
        std::string linhaFicheiro;
        while(std::getline(f, linhaFicheiro)) {
            std::cout << "> " << linhaFicheiro << "\n";
            executaComando(linhaFicheiro);
        }
    }
}

void Simulador::cmdAjuda() {
    std::cout << "\n  LISTA DE COMANDOS  \n";
    std::cout << "Geral:\n";
    std::cout << "  jardim <lin> <col>    : Cria novo jardim (Max 26x26)\n";
    std::cout << "  avanca [n]            : Avanca n instantes de tempo\n";
    std::cout << "  executa <fich.txt>    : Executa comandos de um ficheiro\n";
    std::cout << "  grava <nome>          : Grava o estado atual\n";
    std::cout << "  recupera <nome>       : Recupera um estado gravado\n";
    std::cout << "  fim                   : Sai do simulador\n\n";

    std::cout << "Jardineiro:\n";
    std::cout << "  entra <l> <c>         : Entra no jardim\n";
    std::cout << "  sai                   : Sai do jardim\n";
    std::cout << "  c / b / e / d         : Move (Cima, Baixo, Esq, Dir)\n";
    std::cout << "  compra <tipo>         : Compra ferramenta (g, a, t, z)\n";
    std::cout << "  pega <id>             : Equipa ferramenta da mochila\n";
    std::cout << "  larga                 : Guarda ferramenta na mochila\n\n";

    std::cout << "Acoes:\n";
    std::cout << "  planta <l> <c> <tipo> : Planta (c=cacto, r=roseira, e=erva, x=exotica)\n";
    std::cout << "  colhe <l> <c>         : Colhe planta\n\n";

    std::cout << "Informacao:\n";
    std::cout << "  lplantas              : Lista info das plantas vivas\n";
    std::cout << "  lferr                 : Lista ferramentas do jardineiro\n";
    std::cout << "  ajuda                 : Mostra este menu\n";
}