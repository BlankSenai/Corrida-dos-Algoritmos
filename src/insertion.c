#include "chamado.h"

void insertion_sort(Chamado *v, int n, Metricas *m) {
    for (int i = 1; i < n; i++) {
        Chamado chave = v[i];
        int j = i - 1;

        // shift dos elementos maiores que a chave para a direita
        // o break explicito evita pular comparacao nao realizada por curto-circuito do &&
        while (j >= 0) {
            m->comparacoes++;
            if (comparar(&v[j], &chave) > 0) {
                v[j + 1] = v[j];
                m->trocas++; // cada deslocamento conta como 1 troca
                j--;
            } else {
                break;
            }
        }

        // posicao final da chave, nao conta como troca
        v[j + 1] = chave;
    }
}
