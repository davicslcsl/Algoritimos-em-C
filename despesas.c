
#include <stdlib.h>
#include <math.h>
#include "despesas.h"

// ========================================
// BLOCO 1 - Definicao da estrutura
// ========================================

struct Despesas {
    float vetor[MAX_DESPESAS];
    int quantidade;
};

// ========================================
// BLOCO 2 - Inicializacao e liberacao
// ========================================

Despesas *criarDespesas(void) {
    Despesas *d = malloc(sizeof(Despesas));

    if (d != NULL) {
        d->quantidade = 0;
    }

    return d;
}

void liberarDespesas(Despesas *d) {
    free(d);
}

// ========================================
// BLOCO 3 - Funcoes de verificacao
// ========================================

int quantidadeDespesas(const Despesas *d) {
    if (d == NULL) {
        return 0;
    }

    return d->quantidade;
}

int despesasCheias(const Despesas *d) {
    if (d == NULL) {
        return 1;
    }

    return d->quantidade >= MAX_DESPESAS;
}

int despesasVazias(const Despesas *d) {
    if (d == NULL) {
        return 1;
    }

    return d->quantidade == 0;
}

static int posicaoValida(const Despesas *d, int pos) {
    return pos >= 0 && pos < d->quantidade;
}

// ========================================
// BLOCO 4 - Create (Registrar despesas)
// ========================================

int registrarDespesa(Despesas *d, float valor) {

    if (d == NULL || despesasCheias(d) || !isfinite(valor) || valor < 0) {
        return 0;
    }

    d->vetor[d->quantidade] = valor;
    d->quantidade++;

    return 1;
}

// ========================================
// BLOCO 5 - Read (Consultar despesas)
// ========================================

int consultarDespesa(const Despesas *d, int pos, float *valor) {
    if (d == NULL || valor == NULL || !posicaoValida(d, pos)) {
        return 0;
    }

    *valor = d->vetor[pos];
    return 1;
}

double totalDespesas(const Despesas *d) {
    if (d == NULL || despesasVazias(d)) {
        return 0.0;
    }

    double total = 0.0;
    for (int i = 0; i < d->quantidade; i++) {
        total += d->vetor[i];
    }

    return total;
}

double mediaDespesas(const Despesas *d) {
    if (d == NULL || despesasVazias(d)) {
        return 0.0;
    }

    return totalDespesas(d) / d->quantidade;
}

int maiorDespesa(const Despesas *d) {
    if (d == NULL || despesasVazias(d)) {
        return -1;
    }

    int idxMaior = 0;
    for (int i = 1; i < d->quantidade; i++) {
        if (d->vetor[i] > d->vetor[idxMaior]) {
            idxMaior = i;
        }
    }

    return idxMaior;
}

int menorDespesa(const Despesas *d) {
    if (d == NULL || despesasVazias(d)) {
        return -1;
    }

    int idxMenor = 0;
    for (int i = 1; i < d->quantidade; i++) {
        if (d->vetor[i] < d->vetor[idxMenor]) {
            idxMenor = i;
        }
    }

    return idxMenor;
}

// ========================================
// BLOCO 6 - Update (Alterar despesas)
// ========================================

int alterarDespesa(Despesas *d, int pos, float valor) {
    if (d == NULL || !posicaoValida(d, pos) || !isfinite(valor) || valor < 0) {
        return 0;
    }

    d->vetor[pos] = valor;
    return 1;
}

// ========================================
// BLOCO 7 - Delete (Deletar despesas)
// ========================================

int deletarDespesa(Despesas *d, int pos) {
    if (d == NULL || !posicaoValida(d, pos)) {
        return 0;
    }

    for (int i = pos; i < d->quantidade - 1; i++) {
        d->vetor[i] = d->vetor[i + 1];
    }

    d->quantidade--;
    return 1;
}

void deletarTodas(Despesas *d) {
    if (d != NULL) {
        d->quantidade = 0;
    }
}
