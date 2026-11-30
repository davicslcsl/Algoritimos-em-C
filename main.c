#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "despesas.h"

//Declaracao das funcoes auxiliares

int lerInteiro(const char *mensagem, int *valor);
int lerFloat(const char *mensagem, float *valor);
int lerPosicao(const Despesas *d, int *pos);
int confirmar(const char *mensagem);
void exibirDespesas(const Despesas *d);

// Declaracao dos menus

void menuRegistrar(Despesas *d);
void menuConsultar(const Despesas *d);
void menuAlterar(Despesas *d);
void menuDeletar(Despesas *d);

// =====================================
// BLOCO 1 - Funcoes auxiliares
// =====================================

int lerInteiro(const char *mensagem, int *valor) {
    char buffer[100];
    char extra;

    while (1) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0; // Erro de leitura
        }

        // Verifica se leu exatamente um inteiro e nenhum caractere invalido apos ele
        if (sscanf(buffer, " %d %c", valor, &extra) == 1) {
            return 1;
        }

        printf("Entrada invalida! Digite um numero inteiro.\n");
    }
}

int lerFloat(const char *mensagem, float *valor) {
    char buffer[100];
    char extra;

    while (1) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0; // Erro de leitura
        }

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ',') {
                buffer[i] = '.';
            }
        }

        // So aceita se tiver um numero e mais nada junto dele
        if (sscanf(buffer, " %f %c", valor, &extra) == 1) {
            return 1;
        }

        printf("Entrada invalida! Digite apenas um valor numerico (ex: 12.50 ou 12,50).\n");
    }
}

int lerPosicao(const Despesas *d, int *pos) {
    char mensagem[60];
    int numero;
    int qtd = quantidadeDespesas(d);

    snprintf(mensagem, sizeof(mensagem), "Digite o numero da despesa (1 a %d): ", qtd);

    if (!lerInteiro(mensagem, &numero)) {
        return 0;
    }

    if (numero < 1 || numero > qtd) {
        printf("Numero de despesa invalido!\n");
        return 0;
    }

    *pos = numero - 1;
    return 1;
}

int confirmar(const char *mensagem) {
    char buffer[100];
    char resposta;
    char extra;

    while (1) {
        printf("%s (S/N): ", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }

        if (sscanf(buffer, " %c %c", &resposta, &extra) == 1) {
            resposta = (char)toupper((unsigned char)resposta);
            if (resposta == 'S') {
                return 1;
            }
            if (resposta == 'N') {
                return 0;
            }
        }

        printf("Opcao invalida! Digite S para Sim ou N para Nao.\n");
    }
}

void exibirDespesas(const Despesas *d) {
    int qtd = quantidadeDespesas(d);
    float valor;

    if (despesasVazias(d)) {
        printf("\nNenhuma despesa registrada.\n");
        return;
    }

    printf("\n--- Lista de Despesas ---\n");
    for (int i = 0; i < qtd; i++) {
        if (consultarDespesa(d, i, &valor)) {
            printf("%d - R$ %.2f\n", i + 1, valor);
        }
    }
    printf("-------------------------\n");
}

// =====================================
// BLOCO 2 - Menu de registro (Create)
// =====================================

void menuRegistrar(Despesas *d) {
    float valor;

    if (despesasCheias(d)) {
        printf("\nLimite de despesas atingido!\n");
        return;
    }

    do {
        printf("\nDespesa %d\n", quantidadeDespesas(d) + 1);
        if (!lerFloat("Digite o valor: R$ ", &valor)) {
            return;
        }

        if (registrarDespesa(d, valor)) {
            printf("Despesa registrada com sucesso!\n");
        }
        else {
            printf("Valor invalido! A despesa nao pode ser negativa.\n");
        }

        if (despesasCheias(d)) {
            printf("Limite de despesas atingido!\n");
            break;
        }

    } while (confirmar("Deseja registrar outra despesa?"));
}

// =====================================
// BLOCO 3 - Menu de consulta (Read)
// =====================================

void menuConsultar(const Despesas *d) {
    int opcao = 0;
    int pos;
    float valor;

    while (opcao != 6) {

        printf("\n======== Consultar ========\n");
        printf("1 - Listar todas\n");
        printf("2 - Consultar uma despesa\n");
        printf("3 - Total das despesas\n");
        printf("4 - Media das despesas\n");
        printf("5 - Maior e menor despesa\n");
        printf("6 - Voltar\n");

        if (!lerInteiro("Digite uma opcao: ", &opcao)) {
            return;
        }

        if (opcao >= 1 && opcao <= 5 && despesasVazias(d)) {
            printf("\nNenhuma despesa registrada.\n");
        }
        else if (opcao == 1) {
            exibirDespesas(d);
        }
        else if (opcao == 2) {
            if (lerPosicao(d, &pos) && consultarDespesa(d, pos, &valor)) {
                printf("Despesa %d - R$ %.2f\n", pos + 1, valor);
            }
        }
        else if (opcao == 3) {
            printf("\nTotal: R$ %.2f\n", totalDespesas(d));
        }
        else if (opcao == 4) {
            printf("\nMedia: R$ %.2f\n", mediaDespesas(d));
        }
        else if (opcao == 5) {
            pos = maiorDespesa(d);
            consultarDespesa(d, pos, &valor);
            printf("\nMaior: despesa %d - R$ %.2f\n", pos + 1, valor);

            pos = menorDespesa(d);
            consultarDespesa(d, pos, &valor);
            printf("Menor: despesa %d - R$ %.2f\n", pos + 1, valor);
        }
        else if (opcao != 6) {
            printf("Digite uma opcao valida (1 a 6)!\n");
        }
    }
}

// =====================================
// BLOCO 4 - Menu de alteracao (Update)
// =====================================

void menuAlterar(Despesas *d) {
    int pos;
    float valor;

    if (despesasVazias(d)) {
        printf("\nNenhuma despesa registrada.\n");
        return;
    }

    do {
        exibirDespesas(d);

        if (lerPosicao(d, &pos)) {
            if (!lerFloat("Digite o novo valor: R$ ", &valor)) {
                return;
            }

            if (alterarDespesa(d, pos, valor)) {
                printf("Despesa alterada com sucesso!\n");
            }
            else {
                printf("Valor invalido! A despesa nao pode ser negativa.\n");
            }
        }

    } while (confirmar("Deseja alterar outra despesa?"));
}

// =====================================
// BLOCO 5 - Menu de exclusao (Delete)
// =====================================

void menuDeletar(Despesas *d) {
    int opcao = 0;
    int pos;

    while (opcao != 3) {

        if (despesasVazias(d)) {
            printf("\nNenhuma despesa registrada.\n");
            return;
        }

        printf("\n======== Deletar ========\n");
        printf("1 - Deletar uma despesa\n");
        printf("2 - Deletar todas\n");
        printf("3 - Voltar\n");

        if (!lerInteiro("Digite uma opcao: ", &opcao)) {
            return;
        }

        if (opcao == 1) {
            exibirDespesas(d);

            if (lerPosicao(d, &pos) && confirmar("Deseja mesmo deletar essa despesa?")) {
                deletarDespesa(d, pos);
                printf("Despesa deletada com sucesso!\n");
            }
        }
        else if (opcao == 2) {
            if (confirmar("Deseja mesmo deletar todas as despesas?")) {
                deletarTodas(d);
                printf("Todas as despesas foram deletadas!\n");
            }
        }
        else if (opcao != 3) {
            printf("Digite uma opcao valida (1 a 3)!\n");
        }
    }
}

// =====================================
// BLOCO 6 - Funcao principal
// =====================================
int main(void) {

    Despesas *d = criarDespesas();
    int opcao = 0;

    if (d == NULL) {
        printf("Erro na alocacao de memoria\n");
        return 1;
    }

    while (opcao != 5) {

        printf("\n======== Despesas ========\n");
        printf("1 - Registrar despesas\n");
        printf("2 - Consultar despesas\n");
        printf("3 - Alterar despesas\n");
        printf("4 - Deletar despesas\n");
        printf("5 - Sair\n");

        if (!lerInteiro("Digite uma opcao: ", &opcao)) {
            break;
        }

        // Create
        if (opcao == 1) {
            menuRegistrar(d);
        }

        // Read
        else if (opcao == 2) {
            menuConsultar(d);
        }

        // Update
        else if (opcao == 3) {
            menuAlterar(d);
        }

        // Delete
        else if (opcao == 4) {
            menuDeletar(d);
        }

        // Verificacao de opcao invalida
        else if (opcao != 5) {
            printf("Digite uma opcao valida (1 a 5)!\n");
        }
    }

    // Liberacao da memoria
    liberarDespesas(d);

    printf("\nAte mais...\n");

    return 0;
}
