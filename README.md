# TAD_algoritimos_e_estrutura_de_dados

TAD de despesas em C. Guarda até 10 valores (em reais) num vetor e tem um CRUD completo pelo menu no terminal.

## Como compilar e rodar

```
gcc -Wall main.c despesas.c -o despesas -lm
./despesas
```

## Arquivos

- `despesas.h`: interface do TAD. O struct fica escondido, só dá pra mexer nele pelas funções.
- `despesas.c`: implementação das funções.
- `main.c`: os menus e as funções de leitura.

## Funções do TAD

| Operação | Funções |
|---|---|
| Criar e liberar | `criarDespesas`, `liberarDespesas` |
| Verificar | `quantidadeDespesas`, `despesasCheias`, `despesasVazias` |
| Create | `registrarDespesa` |
| Read | `consultarDespesa`, `totalDespesas`, `mediaDespesas`, `maiorDespesa`, `menorDespesa` |
| Update | `alterarDespesa` |
| Delete | `deletarDespesa`, `deletarTodas` |

## Observações

- No menu as despesas são numeradas a partir do 1. Dentro do TAD o índice começa em 0, então o `main.c` subtrai 1 antes de chamar as funções.
- `maiorDespesa` e `menorDespesa` devolvem o índice da despesa (ou -1 se não tiver nenhuma).
- Valores negativos, `nan` e `inf` são recusados.
- Dá pra digitar o valor com ponto ou com vírgula (`12.50` ou `12,50`).
- Apagar uma ou todas as despesas pede confirmação antes.
