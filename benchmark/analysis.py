import csv

import matplotlib.pyplot as plt
import numpy as np


def clean(values):
    values = np.array(values, dtype=float)
    mean = np.mean(values)
    std = np.std(values, ddof=1)
    kept = values[np.abs(values - mean) <= 2 * std]
    return kept


def read_results():
    groups = {}
    with open("benchmark/results.csv", newline="") as file:
        for row in csv.DictReader(file):
            if int(row["Batch"]) != 10:
                raise ValueError("Run benchmark with BATCH = 10")
            key = (row["Sort"], int(row["Size"]))
            group = groups.setdefault(key, {"same": [], "random": [], "floor": 0})
            group[row["Mode"]].append(float(row["Time"]))
            group["floor"] = float(row["Tick"]) / int(row["Batch"])
    for name in ["Cocktail", "Quick"]:
        for size in range(200, 4001, 200):
            group = groups.get((name, size))
            if group is None or len(group["same"]) != 10 or len(group["random"]) != 10:
                raise ValueError(f"Incomplete results: {name}, n={size}")
    if len(groups) != 40:
        raise ValueError("Unexpected groups in results.csv")
    return groups


def summarize(groups):
    rows = []
    for (name, size), group in sorted(groups.items()):
        same = clean(group["same"])
        random = clean(group["random"])
        same_var = np.var(same, ddof=1)
        random_var = np.var(random, ddof=1)
        instrument_var = max(same_var, group["floor"] ** 2 / 6)
        data_var = max(0, random_var - same_var)
        instrument = np.sqrt(instrument_var / len(random))
        chance = np.sqrt(data_var / len(random))
        total = np.hypot(instrument, chance)
        rows.append(
            [
                name,
                size,
                np.mean(random),
                instrument,
                chance,
                total,
            ]
        )
    with open("benchmark/summary.csv", "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["Sort", "Size", "Mean", "Instrument", "Random", "Total"])
        writer.writerows(rows)
    return rows


def fit_models(name, rows):
    data = [row for row in rows if row[0] == name]
    x = np.array([row[1] for row in data], dtype=float)
    y = np.array([row[2] for row in data])
    error = np.array([row[5] for row in data])
    models = {
        "n": lambda n: n,
        "n log n": lambda n: n * np.log(n),
        "n^2": lambda n: n**2,
        "n^3": lambda n: n**3,
    }
    scores = []
    plt.figure(figsize=(9, 6))
    plt.errorbar(x, y, yerr=error, fmt="o", capsize=4, label="Measurements")
    grid = np.linspace(x.min(), x.max(), 300)
    for label, func in models.items():
        f = func(x)
        a = np.sum(f * y) / np.sum(f**2)
        predicted = a * f
        rmse = np.sqrt(np.mean((predicted - y) ** 2))
        relative = np.sqrt(np.mean(((predicted - y) / np.maximum(y, 1e-12)) ** 2))
        scores.append([name, label, a, rmse, relative])
        plt.plot(grid, a * func(grid), label=label)
    plt.xlabel("Number of houses")
    plt.ylabel("CPU time per sort (s)")
    plt.title(name + " Sort")
    plt.grid(alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig("benchmark/" + name.lower() + "_fit.png", dpi=180)
    plt.close()
    return scores


def compare(rows):
    plt.figure(figsize=(9, 6))
    for name in ["Cocktail", "Quick"]:
        data = [row for row in rows if row[0] == name]
        plt.errorbar(
            [row[1] for row in data],
            [row[2] for row in data],
            yerr=[row[5] for row in data],
            fmt="o-",
            capsize=3,
            label=name,
        )
    plt.xticks(range(200, 4001, 400))
    plt.xlabel("Number of houses")
    plt.ylabel("CPU time per sort (s)")
    plt.legend()
    plt.grid(alpha=0.3)
    plt.tight_layout()
    plt.savefig("benchmark/graph.png", dpi=180)
    plt.close()


def main():
    groups = read_results()
    rows = summarize(groups)
    scores = fit_models("Cocktail", rows) + fit_models("Quick", rows)
    with open("benchmark/models.csv", "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["Sort", "Model", "A", "RMSE", "RelativeRMSE"])
        writer.writerows(scores)
    compare(rows)
    print("Analysis saved in benchmark folder")


if __name__ == "__main__":
    main()
