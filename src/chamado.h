#ifndef CHAMADO_H
#define CHAMADO_H

typedef struct {
    int  id;
    char cliente[50];
    int  prioridade; // 1 a 5
    int  tempo_aberto; // em minutos desde a abertura
} Chamado;

typedef struct {
    long comparacoes;
    long trocas;
} Metricas;

typedef enum {
    CENARIO_ALEATORIO,
    CENARIO_ORDENADO,
    CENARIO_INVERSO
} Cenario;


// gera n registros no vetor de acordo com o cenario, com seed para garantir reprodutibilidade aleatória
void gerar_dados(Chamado *v, int n, Cenario c, unsigned int seed);

// copia n elementos de origem pro destino
void copiar_vetor(const Chamado *origem, Chamado *destino, int n);


// compara dois chamados para ordenacao, seguindo o criterio de prioridade ASC e tempo_aberto DESC
int comparar(const Chamado *a, const Chamado *b);

// algoritmos de ordenacao, cada um ordena e atualiza as metricas
void bubble_sort(Chamado *v, int n, Metricas *m);
void selection_sort(Chamado *v, int n, Metricas *m);
void insertion_sort(Chamado *v, int n, Metricas *m);

#endif
