from pathlib import Path
import numpy as np
import matplotlib.pyplot as plt

folder = Path(__file__).resolve().parent
data = np.genfromtxt(folder / "benchmark_results.csv", delimiter=",", names=True)
n = np.unique(data["n"])
fig, axes = plt.subplots(1, 2, figsize=(12, 4.8), layout="constrained")


def draw(ax, column, title, color):
    means = []
    errors = []
    for size in n:
        times = data[column][data["n"] == size]
        means.append(times.mean())
        errors.append(times.std(ddof=1) / np.sqrt(len(times)))

    y = np.array(means)
    b, log_a = np.polyfit(np.log(n), np.log(y), 1)
    a = np.exp(log_a)
    diff = y - a * n**b
    r2 = 1 - sum(diff**2) / sum((y - y.mean())**2)
    rmsd = np.sqrt(np.mean(diff**2))
    mape = np.mean(abs(diff) / y) * 100

    grid = np.linspace(n.min(), n.max(), 200)
    ax.plot(grid, a * grid**b, color=color, label="Степенная модель")
    ax.errorbar(n, y, yerr=errors, fmt="o", color="#182e46", capsize=4,
                label="Среднее ± стандартная ошибка")
    ax.set(title=title, xlabel="Количество домов", ylabel="Время, мс")
    ax.set_xticks(n)
    ax.set_ylim(bottom=0)
    ax.grid(alpha=0.2)
    ax.legend(loc="upper left")
    print(title)
    print(f"a = {a:.6e}, b = {b:.6f}, R² = {r2:.6f}")
    print(f"RMSD = {rmsd:.4f} мс, MAPE = {mape:.2f} %")


draw(axes[0], "shell_ms", "Сортировка Шелла", "#087970")
draw(axes[1], "patience_ms", "Терпеливая сортировка", "#bc5027")
fig.savefig(folder / "sorting_benchmark.png", dpi=200)
