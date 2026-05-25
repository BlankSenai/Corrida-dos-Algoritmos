#include "chamado.h"

void selection_sort(Chamado *v, int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int idx_min = i;

        // procura o indice do menor elemento em v[i..n-1]
        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (comparar(&v[j], &v[idx_min]) < 0) {
                idx_min = j;
            }
        }

        // so troca se o minimo for diferente da posicao atual
        if (idx_min != i) {
            Chamado aux = v[i];
            v[i] = v[idx_min];
            v[idx_min] = aux;
            m->trocas++;
        }
    }
}
