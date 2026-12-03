import csv

import matplotlib.pyplot as plt
import numpy as np

data = {}

with open("benchmark/results.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        size = int(row["Size"])
        time = float(row["Time"])

        if size not in data:
            data[size] = []

        data[size].append(time)

sizes = []
mean_times = []
errors = []

for size in sorted(data):
    times = data[size]

    mean_time = np.mean(times)
    std = np.std(times, ddof=1)
    error = std / np.sqrt(len(times))

    sizes.append(size)
    mean_times.append(mean_time)
    errors.append(error)

    print(f"Size: {size}")
    print(f"Mean time: {mean_time:.9f} s")
    print(f"Error: {error:.9f} s")
    print()

sizes = np.array(sizes)
mean_times = np.array(mean_times)
errors = np.array(errors)

a, b, c = np.polyfit(sizes, mean_times, 2)

print(f"a = {a:.12e}")
print(f"b = {b:.12e}")
print(f"c = {c:.12e}")

model_times = a * sizes**2 + b * sizes + c

differences = mean_times - model_times

rmse = np.sqrt(np.mean(differences**2))

print(f"RMSE: {rmse:.9f} s")

fit_sizes = np.linspace(min(sizes), max(sizes), 1000)

fit_times = a * fit_sizes**2 + b * fit_sizes + c

plt.figure(figsize=(10, 6))

plt.errorbar(sizes, mean_times, yerr=errors, fmt="o", capsize=5, label="Mean time")

plt.plot(fit_sizes, fit_times, label="Quadratic fit")

plt.xlabel("Number of houses")
plt.ylabel("Time (s)")
plt.title("Cocktail Sort")

plt.grid(True)
plt.legend()
plt.tight_layout()

plt.savefig("benchmark/graph.png", dpi=300) 

plt.show()
