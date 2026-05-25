#include "chamado.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void preencher_cliente(char *dest, int id) {
    snprintf(dest, 50, "Cliente_%04d", id);
}

void gerar_dados(Chamado *v, int n, Cenario c, unsigned int seed) {
    srand(seed);

    for (int i = 0; i < n; i++) {
        v[i].id = i + 1;
        preencher_cliente(v[i].cliente, v[i].id);

        switch (c) {
            case CENARIO_ALEATORIO:
                v[i].prioridade   = (rand() % 5) + 1;
                v[i].tempo_aberto = rand() % 10000;
                break;

            case CENARIO_ORDENADO:

                // prioridade crescente e tempo aberto decrescente
                v[i].prioridade = (i * 5 / n) + 1;
                if (v[i].prioridade > 5) v[i].prioridade = 5;
                v[i].tempo_aberto = n - i;
                break;

            case CENARIO_INVERSO:

                // espelha o cenario ordenado com prioridade decrescente e tempo aberto crescente (pior caso)
                v[i].prioridade = 5 - (i * 5 / n);
                if (v[i].prioridade < 1) v[i].prioridade = 1;
                v[i].tempo_aberto = i + 1;
                break;
        }
    }
}

void copiar_vetor(const Chamado *origem, Chamado *destino, int n) {
    memcpy(destino, origem, sizeof(Chamado) * n);
}

int comparar(const Chamado *a, const Chamado *b) {
    if (a->prioridade != b->prioridade) {
        return a->prioridade - b->prioridade;
    }
    return b->tempo_aberto - a->tempo_aberto;
}
