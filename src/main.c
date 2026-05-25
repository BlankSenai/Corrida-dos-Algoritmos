#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "chamado.h"

// seed fixa para reprodutibilidade dos cenarios aleatorios
#define SEED_BASE 42

// ponteiro pra funcao de ordenacao, todas tem a mesma assinatura
typedef void (*FuncaoOrdenacao)(Chamado *v, int n, Metricas *m);

typedef struct {
    const char *nome;
    FuncaoOrdenacao func;
} Algoritmo;

typedef struct {
    const char *nome;
    Cenario tipo;
} CenarioInfo;

int main(void) {
    // lista dos algoritmos pra rodar (todo: adicionar outros depois)
    Algoritmo algoritmos[] = {
        {"bubble", bubble_sort},
        {"selection", selection_sort},
        {"insertion", insertion_sort},
    };
    int n_algoritmos = sizeof(algoritmos) / sizeof(algoritmos[0]);

    CenarioInfo cenarios[] = {
        {"aleatorio", CENARIO_ALEATORIO},
        {"ordenado",  CENARIO_ORDENADO},
        {"inverso",   CENARIO_INVERSO},
    };
    int n_cenarios = sizeof(cenarios) / sizeof(cenarios[0]);

    int tamanhos[] = {100, 1000, 10000};
    int n_tamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]);

    // abre o CSV de saida, com cabecalho fixo
    FILE *csv = fopen("evidencias/resultados.csv", "w");
    if (!csv) {
        fprintf(stderr, "erro: nao abriu evidencias/resultados.csv (rodando da raiz do projeto?)\n");
        return 1;
    }
    fprintf(csv, "algoritmo,cenario,tamanho,comparacoes,trocas,tempo_ms\n");

    printf("=== Atividade de Ordenação ===\n\n");

    for (int ic = 0; ic < n_cenarios; ic++) {
        for (int it = 0; it < n_tamanhos; it++) {
            int n = tamanhos[it];

            // vetor base do par (cenario, tamanho) atual, cada algoritmo recebe uma copia limpa
            Chamado *base = malloc(sizeof(Chamado) * n);
            if (!base) {
                fprintf(stderr, "erro: malloc falhou para n=%d\n", n);
                fclose(csv);
                return 1;
            }
            gerar_dados(base, n, cenarios[ic].tipo, SEED_BASE);

            for (int ia = 0; ia < n_algoritmos; ia++) {
                Chamado *copia = malloc(sizeof(Chamado) * n);
                if (!copia) {
                    fprintf(stderr, "erro: malloc falhou para n=%d\n", n);
                    free(base);
                    fclose(csv);
                    return 1;
                }
                copiar_vetor(base, copia, n);

                Metricas m = {0, 0};

                // imprime o cabecalho da linha antes de rodar, para visualizar
                printf("[%-9s] cenario=%-9s n=%-5d ", algoritmos[ia].nome, cenarios[ic].nome, n);
                fflush(stdout);

                clock_t inicio = clock();
                algoritmos[ia].func(copia, n, &m);
                clock_t fim = clock();
                double tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

                printf("comp=%-12ld trocas=%-12ld tempo=%.2f ms\n",
                       m.comparacoes, m.trocas, tempo_ms);

                fprintf(csv, "%s,%s,%d,%ld,%ld,%.2f\n",
                        algoritmos[ia].nome, cenarios[ic].nome, n,
                        m.comparacoes, m.trocas, tempo_ms);

                free(copia);
            }

            free(base);
            printf("\n");
        }
    }

    fclose(csv);
    printf("Finalizado, resultados em evidencias/resultados.csv\n");
    return 0;
}
