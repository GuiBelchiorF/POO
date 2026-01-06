#pragma once

namespace Settings {

    // Solo (Valores iniciais aleatórios)
    const int AGUA_INICIAL_MIN = 80;
    const int AGUA_INICIAL_MAX = 100;
    const int NUTR_INICIAL_MIN = 40;
    const int NUTR_INICIAL_MAX = 50;

    // Ferramentas
    const int CAPACIDADE_INICIAL_REGADOR = 200;
    const int QTD_INICIAL_ADUBO = 100;
    const int N_FERRAMENTAS_INICIAIS = 3;

    // Cacto
    const int CACTO_AGUA_A_MAIS_MORTE = 3;   // Morre se agua > 100 por 3 instantes
    const int CACTO_NUTR_ZERO_MORTE = 3;     // Morre se nutriente = 0 por 3 instantes

    // Roseira
    const int ROSEIRA_AGUA_INICIAL = 25;
    const int ROSEIRA_NUTR_INICIAL = 25;

    // Erva Daninha
    const int ERVA_AGUA_INICIAL = 5;
    const int ERVA_NUTR_INICIAL = 5;
    const int ERVA_VIDA_MAX = 60; // Morre passados 60 instantes
    const int ERVA_COOLDOWN_REPRODUCAO = 5; // 5 instantes desde a última vez

    // Jardineiro (Limites por turno)
    const int JARDINEIRO_LIMITE_COLHEITA = 5;
    const int JARDINEIRO_LIMITE_PLANTA = 2;
    const int JARDINEIRO_LIMITE_MOVIMENTO = 10;

}