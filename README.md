# Corrida dos Algoritmos — Ordenação de Chamados de Suporte

Atividade prática em dupla de Programação em C: implementação e comparação dos algoritmos de ordenação **Bubble**, **Selection** e **Insertion** aplicados a uma fila de chamados de suporte.

## Contexto

Uma empresa recebe chamados com diferentes níveis de prioridade e diferentes tempos de espera. O atendimento deve respeitar o SLA: chamados críticos primeiro, e dentro da mesma prioridade, quem está esperando há mais tempo vem antes.

**Chave de ordenação:** prioridade ASC, desempate por tempo de abertura DESC.

```c
typedef struct {
    int  id;
    char cliente[50];
    int  prioridade;     // 1 (crítica) a 5 (baixa)
    int  tempo_aberto;   // minutos desde a abertura
} Chamado;
```

## Como rodar

Requer `gcc`, `make` e `python` com `matplotlib`.

```bash
make            # compila
./ordenacao     # roda os 27 testes (3 algoritmos x 3 cenários x 3 tamanhos)
python scripts/gerar_graficos.py   # gera os 3 PNGs em evidencias/
```

No Windows com MSYS2/UCRT64 o binário é `ordenacao.exe`.

## Cenários e métricas

Cada algoritmo é executado em 3 cenários e 3 tamanhos (`n = 100, 1000, 10000`), contabilizando:

- **comparações** — toda chamada a `comparar()`
- **trocas** — 1 swap completo no Bubble e Selection; 1 deslocamento (shift) no Insertion
- **tempo_ms** — medido com `clock()`

Cenários:

| Cenário | Descrição |
|---|---|
| `aleatorio` | Prioridades 1-5 e tempos 0-9999 com seed fixa = 42 (reprodutível) |
| `ordenado` | Já em ordem crescente conforme a chave |
| `inverso` | Pior caso teórico para Bubble e Insertion |

## Tabela comparativa (n = 10.000)

Números extraídos de [evidencias/resultados.csv](evidencias/resultados.csv).

| Algoritmo | Cenário | Comparações | Trocas | Tempo (ms) |
|---|---|---:|---:|---:|
| bubble    | aleatorio | 49.983.675 | 25.179.860 | 314 |
| selection | aleatorio | 49.995.000 |      9.995 | 254 |
| insertion | aleatorio | 25.189.852 | 25.179.860 |  88 |
| bubble    | ordenado  |      9.999 |          0 |   0 |
| selection | ordenado  | 49.995.000 |          0 | 198 |
| insertion | ordenado  |      9.999 |          0 |   0 |
| bubble    | inverso   | 49.995.000 | 49.995.000 | 241 |
| selection | inverso   | 49.995.000 |      5.000 | 196 |
| insertion | inverso   | 49.995.000 | 49.995.000 | 187 |

Visualizações nos PNGs em [evidencias/](evidencias/).

## Conclusão técnica

**No cenário ordenado**, Insertion e Bubble (este graças ao *early exit*) reconhecem que não há trabalho a fazer e terminam em `n - 1` comparações com zero trocas — tempo desprezível. Selection é o pior nesse caso: continua executando suas `n(n-1)/2` comparações independentemente do estado de entrada, gastando ~200 ms onde os outros gastam zero.

**No cenário aleatório**, Insertion é o mais eficiente em tempo (~88 ms contra ~250-310 ms dos outros), pois sua quantidade de comparações é proporcional ao número de inversões da entrada — em média, metade do pior caso. Bubble e Insertion realizam o mesmo número de trocas (cada inversão precisa ser desfeita), enquanto Selection se destaca por executar muito menos trocas (≤ `n - 1`), o que pode ser decisivo se o custo de mover um registro for alto.

**No cenário inverso**, todos os três fazem `n(n-1)/2` comparações. Bubble e Insertion empatam também em trocas (`n(n-1)/2`), mas Selection mantém o número de trocas limitado a `n/2`. Em tempo, Insertion ainda vence por margem pequena devido ao acesso de memória mais previsível (shift contíguo).

**Resumo para o domínio:** numa fila real de chamados de suporte, novas entradas chegam continuamente e o vetor tende a ficar "quase ordenado" a maior parte do tempo. **Insertion é a escolha mais adequada** para esse perfil — paga quase nada quando a entrada já está ordenada e cresce gradualmente com a desordem. Selection só se justifica se o custo de cada troca for muito mais alto que o de uma comparação (cenário não-aplicável neste estudo, já que `Chamado` é pequeno). Bubble é dominado em todos os cenários — útil apenas didaticamente.

## Estrutura do projeto

```
.
├── src/
│   ├── chamado.h      // struct, Metricas, enum Cenario, protótipos
│   ├── chamado.c      // gerar_dados, comparar, copiar_vetor
│   ├── main.c         // loop dos 27 testes e geração do CSV
│   ├── bubble.c       // Bubble Sort
│   ├── selection.c    // Selection Sort
│   └── insertion.c    // Insertion Sort
├── scripts/
│   └── gerar_graficos.py   // gera os 3 PNGs a partir do CSV
├── evidencias/
│   ├── resultados.csv
│   ├── execucao.txt
│   └── grafico_*.png
├── Makefile
└── README.md
```

## Autoria

- **Gabriel Blank** — infraestrutura (struct, gerador, main, Makefile), Bubble Sort, script Python de gráficos.
- **Juan Carlos Soares** — Selection Sort, Insertion Sort, evidências.

O histórico de commits (`git log`) reflete a autoria individual de cada algoritmo.

## Sobre uso de IA

O script `scripts/gerar_graficos.py` foi gerado com auxílio de IA (Claude). Trata-se de uma ferramenta auxiliar de visualização — os algoritmos em C foram implementados pelos próprios estudantes, e os números nas tabelas e nos gráficos vêm direto da execução do programa em `src/`.
