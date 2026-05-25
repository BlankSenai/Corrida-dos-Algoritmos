"""Le evidencias/resultados.csv e gera graficos comparativos em PNG."""

import csv
from collections import defaultdict
from pathlib import Path

try:
    import matplotlib.pyplot as plt
except ImportError:
    raise SystemExit(
        "erro: matplotlib nao instalado. instale com: pip install matplotlib"
    )

BASE = Path(__file__).resolve().parent.parent
CSV_PATH = BASE / "evidencias" / "resultados.csv"
OUT_DIR = BASE / "evidencias"

# ordem fixa para legenda consistente entre os graficos
CENARIOS = ["aleatorio", "ordenado", "inverso"]
CORES_ALGO = {
    "bubble":    "#d62728",  # vermelho
    "selection": "#1f77b4",  # azul
    "insertion": "#2ca02c",  # verde
}
MARCADORES = {
    "bubble":    "o",
    "selection": "s",
    "insertion": "^",
}


def carregar_csv(path):
    """Retorna dict[metrica][cenario][algoritmo] = lista ordenada de (tamanho, valor)."""
    dados = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))
    with open(path, encoding="utf-8") as f:
        for row in csv.DictReader(f):
            algo = row["algoritmo"]
            cen  = row["cenario"]
            tam  = int(row["tamanho"])
            for metrica in ("comparacoes", "trocas", "tempo_ms"):
                dados[metrica][cen][algo].append((tam, float(row[metrica])))
    # ordena por tamanho dentro de cada serie
    for m in dados:
        for c in dados[m]:
            for a in dados[m][c]:
                dados[m][c][a].sort()
    return dados


def plotar(dados_metrica, titulo, nome_arquivo, label_y):
    """Gera figura com 3 subplots (um por cenario), uma linha por algoritmo."""
    fig, axes = plt.subplots(1, 3, figsize=(15, 5), sharey=True)
    fig.suptitle(titulo, fontsize=14, fontweight="bold")

    for ax, cenario in zip(axes, CENARIOS):
        ax.set_title(cenario)
        ax.set_xlabel("tamanho (n)")
        ax.set_xscale("log")
        # symlog suporta zero (importante para 'trocas' no cenario ordenado)
        ax.set_yscale("symlog", linthresh=1)
        ax.grid(True, which="both", linestyle="--", alpha=0.4)

        for algo in sorted(dados_metrica.get(cenario, {}).keys()):
            pontos = dados_metrica[cenario][algo]
            xs = [p[0] for p in pontos]
            ys = [p[1] for p in pontos]
            ax.plot(
                xs, ys,
                marker=MARCADORES.get(algo, "x"),
                color=CORES_ALGO.get(algo),
                label=algo,
                linewidth=2,
                markersize=8,
            )
        ax.legend(loc="best")

    axes[0].set_ylabel(label_y)
    plt.tight_layout()
    out = OUT_DIR / nome_arquivo
    plt.savefig(out, dpi=120, bbox_inches="tight")
    plt.close()
    print(f"gerado: {out}")


def main():
    if not CSV_PATH.exists():
        raise SystemExit(
            f"erro: {CSV_PATH} nao existe. rode ./ordenacao primeiro para gerar o CSV."
        )
    dados = carregar_csv(CSV_PATH)
    plotar(
        dados["comparacoes"],
        "Comparações por tamanho",
        "grafico_comparacoes_por_tamanho.png",
        "comparações",
    )
    plotar(
        dados["trocas"],
        "Trocas por tamanho",
        "grafico_trocas_por_tamanho.png",
        "trocas",
    )
    plotar(
        dados["tempo_ms"],
        "Tempo (ms) por tamanho",
        "grafico_tempo_por_tamanho.png",
        "tempo (ms)",
    )


if __name__ == "__main__":
    main()
