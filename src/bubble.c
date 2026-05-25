#include "chamado.h"

void bubble_sort(Chamado *v, int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;

        // a cada passe, o maior elemento passa pro fim, entao a cada iteracao
        // o limite do passe seguinte diminui em 1
        for (int j = 0; j < n - 1 - i; j++) {
            m->comparacoes++;
            if (comparar(&v[j], &v[j + 1]) > 0) {
                Chamado aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                m->trocas++;
                trocou = 1;
            }
        }

        // se um passe inteiro nao trocou nada, o vetor ja esta ordenado
        if (!trocou) break;
    }
}
