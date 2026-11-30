#ifndef DESPESAS_H
#define DESPESAS_H

#define MAX_DESPESAS 10

typedef struct Despesas Despesas;

// Inicialização e liberação
Despesas *criarDespesas(void);
void liberarDespesas(Despesas *d);

// Verificações
int quantidadeDespesas(const Despesas *d);
int despesasCheias(const Despesas *d);
int despesasVazias(const Despesas *d);

// Create - Registrar
int registrarDespesa(Despesas *d, float valor);

// Read - Consultar
int consultarDespesa(const Despesas *d, int pos, float *valor);
double totalDespesas(const Despesas *d);
double mediaDespesas(const Despesas *d);
int maiorDespesa(const Despesas *d);
int menorDespesa(const Despesas *d);

// Update - Alterar
int alterarDespesa(Despesas *d, int pos, float valor);

// Delete - Deletar
int deletarDespesa(Despesas *d, int pos);
void deletarTodas(Despesas *d);

#endif
