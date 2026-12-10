import csv

import matplotlib.pyplot as plt
import numpy as np


# исключение выбросов
def clean(values):
    # создание массива
    values = np.array(values, dtype=float)
    # среднее арифметическое
    mean = np.mean(values)
    # стандартное отклонение
    std = np.std(values, ddof=1)
    # убираем значения которые отличаются на два стандартных отклонения (для нормального распределения 95% значений лежит в этом диапазоне)
    kept = values[np.abs(values - mean) <= 2 * std]
    return kept


# чтение и группировка изменений
def read_results():
    groups = {}
    with open("benchmark/results.csv", newline="") as file:
        # DictReader превращает каждую строчку в словарь где в качестве ключей заголовки колонок
        for row in csv.DictReader(file):
            if int(row["Batch"]) != 10:
                raise ValueError("Run benchmark with BATCH = 10")
            # ключ словаря это кортеж из названия сортировки и кол-ва домов
            key = (row["Sort"], int(row["Size"]))
            group = groups.setdefault(key, {"same": [], "random": [], "floor": 0})
            group[row["Mode"]].append(float(row["Time"]))
            group["floor"] = float(row["Tick"]) / int(row["Batch"])
    # проверяем полноту данных
    for name in ["Cocktail", "Quick"]:
        for size in range(200, 4001, 200):
            group = groups.get((name, size))
            if group is None or len(group["same"]) != 10 or len(group["random"]) != 10:
                raise ValueError(f"Incomplete results: {name}, n={size}")
    if len(groups) != 40:
        raise ValueError("Unexpected groups in results.csv")
    return groups


# рассчет среднего времени и погрещностей
def summarize(groups):
    rows = []
    for (name, size), group in sorted(groups.items()):
        same = clean(group["same"])
        random = clean(group["random"])
        # дисперсия
        same_var = np.var(same, ddof=1)
        random_var = np.var(random, ddof=1)
        # приборная погрешность (время в квадрате / 6 это минимальная теоретическая оценка диспресии, нужна если например все значения получатся равными)
        instrument_var = max(same_var, group["floor"] ** 2 / 6)
        # случайная погрешность
        data_var = max(0, random_var - same_var)
        # приборная составляющая среднего
        instrument = np.sqrt(instrument_var / len(random))
        # случайная составляющая среднего
        chance = np.sqrt(data_var / len(random))
        # корень из суммы квадратов (общая погрешность)
        total = np.hypot(instrument, chance)
        # среднее по random потому что надо оценить среднее время сортировки на разных входных данных, а не на одном конкретном наборе домов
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
        # создаем объект позволяющий записывать строки
        writer = csv.writer(file)
        writer.writerow(["Sort", "Size", "Mean", "Instrument", "Random", "Total"])
        writer.writerows(rows)
    return rows


# аппроксимация и оценка сложности
def fit_models(name, rows):
    # выбираем только результаты нужной сортировки
    data = [row for row in rows if row[0] == name]
    # массив размеров деков
    x = np.array([row[1] for row in data], dtype=float)
    # массив средних времен сортировки
    y = np.array([row[2] for row in data])
    # массив общих погрешностей
    error = np.array([row[5] for row in data])
    models = {
        "n": lambda n: n,
        "n log n": lambda n: n * np.log(n),
        "n^2": lambda n: n**2,
        "n^3": lambda n: n**3,
    }
    # список результатов аппроксимации
    scores = []
    # график размером 9 на 6
    plt.figure(figsize=(9, 6))
    # рисуем экспериментальные точки с погрешностями
    plt.errorbar(x, y, yerr=error, fmt="o", capsize=4, label="Measurements")
    # создание равномерной последовательности (создаем 300 равномерно расположенных чисел)
    grid = np.linspace(x.min(), x.max(), 300)
    # дальше метод наименьших квадраотв
    for label, func in models.items():
        f = func(x)
        # формула для поиска главного коэффиуиента (выводится через взятие производной в формуле наименьших квадратов)
        a = np.sum(f * y) / np.sum(f**2)
        # предсказанные значения
        predicted = a * f
        # RMSE — Root Mean Square Error, среднеквадратичная ошибка
        rmse = np.sqrt(np.mean((predicted - y) ** 2))
        # относительная ошибка (нужен просто для оценки результата)
        relative = np.sqrt(np.mean(((predicted - y) / np.maximum(y, 1e-12)) ** 2))
        # сохраняем результаты
        scores.append([name, label, a, rmse, relative])
        # строим кривую модели по 300 точкам
        plt.plot(grid, a * func(grid), label=label)
    # оформление графика
    plt.xlabel("Number of houses")
    plt.ylabel("CPU time per sort (s)")
    plt.title(name + " Sort")
    plt.grid(alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig("benchmark/" + name.lower() + "_fit.png", dpi=180)
    plt.close()
    return scores


# сравнение двух сортировок на графике
def compare(rows):
    # создаем новый график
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
    # просто соединяем экспериментальные точки
    plt.xticks(range(200, 4001, 400))
    plt.xlabel("Number of houses")
    plt.ylabel("CPU time per sort (s)")
    plt.legend()
    plt.grid(alpha=0.3)
    plt.tight_layout()
    plt.savefig("benchmark/graph.png", dpi=180)
    plt.close()


def main():
    # читаем исходные измерения и записываем их по группам
    groups = read_results()
    # читаем исходные измерения и распределяем их по группам.
    rows = summarize(groups)
    # получим 8 строк
    scores = fit_models("Cocktail", rows) + fit_models("Quick", rows)
    with open("benchmark/models.csv", "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["Sort", "Model", "A", "RMSE", "RelativeRMSE"])
        writer.writerows(scores)
    compare(rows)
    print("Analysis saved in benchmark folder")


if __name__ == "__main__":
    main()
