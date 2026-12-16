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
    # функции для аппроксимации
    models = {
        "n": lambda n: n,
        "n log n": lambda n: n * np.log(n),
        "n^2": lambda n: n**2,
        "n^3": lambda n: n**3,
    }
    # список результатов аппроксимации
    scores = []
    plt.figure(figsize=(9, 6))
    # рисуем экспериментальные точки с погрешностями
    plt.errorbar(x, y, yerr=error, fmt="o", capsize=4, label="Measurements")
    # создаем 300 равномерно расположенных точек
    grid = np.linspace(x.min(), x.max(), 300)
    for label, func in models.items():
        f = func(x)
        # находим коэффициент методом наименьших квадратов
        a = np.sum(f * y) / np.sum(f**2)
        # значения аппроксимированной функции
        predicted = a * f
        # среднеквадратичная ошибка
        rmse = np.sqrt(np.mean((predicted - y) ** 2))
        # относительная среднеквадратичная ошибка
        relative = np.sqrt(np.mean(((predicted - y) / y) ** 2))
        # сохраняем результаты
        scores.append([name, label, a, rmse, relative])
        # строим кривую модели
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
    plt.yscale("log")
    plt.xscale("log")
    plt.legend()
    plt.grid(alpha=0.3)
    plt.tight_layout()
    plt.savefig("benchmark/graph.png", dpi=180)
    plt.close()


# метод парных точек (чтобы посчитать уголовой коэффициент и доверительный интервал)
def pair_method(rows):
    for name in ["Cocktail", "Quick"]:
        data = [row for row in rows if row[0] == name]
        x = np.array([row[1] for row in data], dtype=float)
        y = np.array([row[2] for row in data])
        log_x = np.log(x)
        log_y = np.log(y)
        half = len(x) // 2
        # угловые коэффициенты по парам точек
        slopes = (log_y[half:] - log_y[:half]) / (log_x[half:] - log_x[:half])
        # средний угловой коэффициент
        mean = np.mean(slopes)
        # погрешность среднего с коэффициентом Стьюдента для доверительной вероятности 0.95 и степеней свободы 9
        error = 2.262 * np.std(slopes, ddof=1) / np.sqrt(len(slopes))
        # доверительный интервал
        lower = mean - error
        upper = mean + error
        # теоретическое значение
        if name == "Cocktail":
            expected = 2
        else:
            # логарифмируем nlog(n), чтобы найти наклон графика в логарифмических координатах
            log_theory = np.log(x * np.log(x))
            # cчитаем теоретические угловые коэффициенты по тем же десяти парам точек, что и в эксперименте и находим их среднее арифметическое
            expected = np.mean(
                (log_theory[half:] - log_theory[:half]) / (log_x[half:] - log_x[:half])
            )
        print(name + " Sort")
        print(f"Mean slope: {mean:.4f}")
        print(f"Error: {error:.4f}")
        print(f"Confidence interval: [{lower:.4f}; {upper:.4f}]")
        print(f"Theoretical slope: {expected:.4f}")
        print(f"Theory confirmed: {lower <= expected <= upper}")
        print()


# оценка влияния младших членов на угловой коэффициент
def check_model(rows):
    for name in ["Cocktail", "Quick"]:
        # выбираем результаты нужной сортировки
        data = [row for row in rows if row[0] == name]
        # массив размеров деков
        x = np.array([row[1] for row in data], dtype=float)
        # массив средних времен сортировки
        y = np.array([row[2] for row in data])
        # находим коэффициенты полной функции
        if name == "Cocktail":
            a, b, c = np.polyfit(x, y, 2)
            main_term = a * x**2
        else:
            # объединяем три массива в элеметны одной матрицы (если умножить матрицу на вектор коэффициентов получим значени функции)
            matrix = np.column_stack((x * np.log(x), x, np.ones(len(x))))
            # ищем такой верктор коэффициентов чтобы величина суммы квадратов была наименьшей (решаем задачу наименьших квадратов)
            # rcond - параметр численного определения ранга матрицы, [0] потому что нам нужны только коэффиуиенты
            a, b, c = np.linalg.lstsq(matrix, y, rcond=None)[0]
            main_term = a * x * np.log(x)
        # значения младших членов
        linear_term = b * x
        free_term = c
        # значения полной функции
        predicted = main_term + linear_term + free_term
        # проверяем возможность логарифмирования
        if np.any(predicted <= 0) or np.any(main_term <= 0):
            print(name + ": Model has non-positive values")
            continue
        # переход к логарифмическим координатам
        log_x = np.log(x)
        log_y = np.log(y)
        log_main = np.log(main_term)
        log_model = np.log(predicted)
        # делим точки на две равные части
        half = len(x) // 2
        # разность логарифмов размеров для каждой пары точек
        dx = log_x[half:] - log_x[:half]
        # угловые коэффициенты экспериментальных точек
        slopes = (log_y[half:] - log_y[:half]) / dx
        # угловые коэффициенты без младших членов
        main_slopes = (log_main[half:] - log_main[:half]) / dx
        # угловые коэффициенты с младшими членами
        model_slopes = (log_model[half:] - log_model[:half]) / dx
        # средние угловые коэффициенты
        mean = np.mean(slopes)
        expected = np.mean(main_slopes)
        model_mean = np.mean(model_slopes)
        # погрешность среднего углового коэффициента
        error = 2.262 * np.std(slopes, ddof=1) / np.sqrt(len(slopes))
        # доверительный интервал
        lower = mean - error
        upper = mean + error
        # изменение наклона при учете младших членов
        slope_change = model_mean - expected
        # исходное и оставшееся расхождения
        difference = mean - expected
        remaining = mean - model_mean
        print(name + " Model")
        print(f"a = {a:.10e}")
        print(f"b = {b:.10e}")
        print(f"c = {c:.10e}")
        print(f"Model slope: {model_mean:.4f}")
        print(f"Slope change: {slope_change:.4f}")
        # доля расхождения устраненная при учете младших членов
        if difference != 0:
            explained = (1 - abs(remaining) / abs(difference)) * 100
            print(f"Explained difference: {explained:.2f}%")
        print(f"Model in interval: {lower <= model_mean <= upper}")
        # относительный вклад младших членов
        linear_percent = linear_term / main_term * 100
        free_percent = free_term / main_term * 100
        # суммарный вклад младших членов
        total_percent = linear_percent + free_percent
        print()
        print(f"{'Size':>6} {'Linear (%)':>12} {'Free (%)':>12} {'Total (%)':>12}")
        # выводим влияние младших членов для нескольких размеров дека
        for i in range(len(x)):
            if x[i] == 200 or x[i] % 1000 == 0:
                print(
                    f"{int(x[i]):>6}"
                    f" {linear_percent[i]:>12.4f}"
                    f" {free_percent[i]:>12.4f}"
                    f" {total_percent[i]:>12.4f}"
                )
        print()


def main():
    # читаем исходные измерения
    groups = read_results()
    # рассчитываем средние значения и погрешности
    rows = summarize(groups)
    # аппроксимируем результаты измерений
    scores = fit_models("Cocktail", rows) + fit_models("Quick", rows)
    # сохраняем результаты аппроксимации
    with open("benchmark/models.csv", "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["Sort", "Model", "A", "RMSE", "RelativeRMSE"])
        writer.writerows(scores)
    compare(rows)
    pair_method(rows)
    check_model(rows)
    print("Analysis saved in benchmark folder")


if __name__ == "__main__":
    main()
