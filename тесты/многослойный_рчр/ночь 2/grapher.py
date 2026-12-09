"""
import sqlite3
import sys

import matplotlib.pyplot as plt


DB_PATH = "history.db"
TABLE_NAME = "history"


def get_column_values(db_path: str, table: str, column: str) -> list:
    # Читает значения столбца column из таблицы table в базе db_path.
    conn = sqlite3.connect(db_path)
    try:
        cur = conn.cursor()

        # Проверяем, что таблица и столбец существуют
        cur.execute(f'PRAGMA table_info("{table}")')
        columns = [row[1] for row in cur.fetchall()]
        if not columns:
            raise ValueError(f"Таблица '{table}' не найдена в базе данных")
        if column not in columns:
            raise ValueError(
                f"Столбец '{column}' не найден. "
                f"Доступные столбцы: {', '.join(columns)}"
            )

        cur.execute(f'SELECT "{column}" FROM "{table}"')
        return [row[0] for row in cur.fetchall()]
    finally:
        conn.close()


def main() -> None:
    column = input("Введите название столбца: ").strip()
    if not column:
        print("Название столбца не может быть пустым", file=sys.stderr)
        sys.exit(1)

    try:
        values = get_column_values(DB_PATH, TABLE_NAME, column)
    except (sqlite3.Error, ValueError) as e:
        print(f"Ошибка: {e}", file=sys.stderr)
        sys.exit(1)

    if not values:
        print("В столбце нет данных", file=sys.stderr)
        sys.exit(1)

    xs = list(range(1, len(values) + 1))
    ys = values

    fig, ax = plt.subplots(figsize=(10, 6))
    ax.scatter(xs, ys, s=25, alpha=0.7, edgecolors="black", linewidths=0.3)

    ax.set_xlabel("Порядковый номер записи")
    ax.set_ylabel(column)
    ax.set_title(f"Точечная диаграмма: {TABLE_NAME}.{column}")
    ax.grid(True, linestyle="--", alpha=0.4)
    fig.tight_layout()

    plt.show()


if __name__ == "__main__":
    main()
"""



"""
import sqlite3
import matplotlib.pyplot as plt

DB_PATH = "history.db"
GROUP_SIZE = 100


def main():
    # --- 1. Читаем значения из БД ---
    conn = sqlite3.connect(DB_PATH)
    try:
        cur = conn.cursor()
        # ORDER BY rowid — чтобы порядок был стабильным и предсказуемым
        cur.execute("SELECT is_correct FROM history ORDER BY rowid")
        rows = cur.fetchall()
    finally:
        conn.close()

    # Оставляем только валидные значения (0/1), отбрасывая NULL и прочее
    values = [int(r[0]) for r in rows if r[0] is not None]

    if not values:
        print("В таблице нет данных для анализа.")
        return

    # --- 2. Разбиваем на группы по GROUP_SIZE и считаем среднее ---
    means = []
    for i in range(0, len(values), GROUP_SIZE):
        group = values[i:i + GROUP_SIZE]      # последняя группа может быть короче
        means.append(sum(group) / len(group)) # len(group) — фактический размер

    # --- 3. Строим точечную диаграмму ---
    x = list(range(1, len(means) + 1))

    plt.figure(figsize=(10, 5))
    plt.scatter(x, means, s=15, color="tab:blue", edgecolors="tab:blue", zorder=3)

    plt.title(f"Среднее значение is_correct по группам из {GROUP_SIZE} записей")
    plt.xlabel("Номер группы")
    plt.ylabel("Среднее is_correct")
    plt.ylim(-0.05, 1.05)
    #plt.xticks(x)
    #plt.grid(True, linestyle="--", alpha=0.5, zorder=0)
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()
"""


"""
import sqlite3
import matplotlib.pyplot as plt
import sys


def load_column(db_path: str, column: str):
    #Загружает значения указанного столбца из таблицы history.
    conn = sqlite3.connect(db_path)
    try:
        # Проверяем, что столбец существует (защита от SQL-инъекций через input)
        cursor = conn.execute("PRAGMA table_info(history)")
        columns = [row[1] for row in cursor.fetchall()]
        if column not in columns:
            raise ValueError(
                f"Столбец '{column}' не найден в {db_path}. "
                f"Доступные столбцы: {columns}"
            )

        cursor = conn.execute(f'SELECT "{column}" FROM history')
        values = [row[0] for row in cursor.fetchall()]
        return values
    finally:
        conn.close()


def main():
    column = input("Введите название столбца: ").strip()
    if not column:
        print("Название столбца не может быть пустым.")
        sys.exit(1)

    databases = [
        ("history_1.db", "red",    "БД 1"),
        ("history_2.db", "green",   "БД 2"),
        ("history_3.db", "blue",  "БД 3"),
        ("history_4.db", "black",  "БД 4"),
        ("history_5.db", "cyan",  "БД 5"),
        ("history_6.db", "magenta",  "БД 6"),
        ("history_7.db", "yellow",  "БД 7"),
        ("history_8.db", "#481f01",  "БД 8"),
    ]

    plt.figure(figsize=(10, 6))

    for db_path, color, label in databases:
        try:
            values = load_column(db_path, column)
        except FileNotFoundError:
            print(f"Файл {db_path} не найден — пропускаем.")
            continue
        except ValueError as e:
            print(f"Ошибка: {e}")
            continue

        if not values:
            print(f"В {db_path} нет данных в столбце '{column}'.")
            continue

        # X — порядковый номер строки, Y — значение столбца.
        # Благодаря этому разное количество строк в БД не мешает:
        # каждая серия просто рисуется по своим индексам.
        x = list(range(len(values)))
        plt.scatter(x, values, color=color, label="",
                    s=25, alpha=0.75)

    plt.title(f"Точечная диаграмма по столбцу '{column}'")
    plt.xlabel("Номер строки")
    plt.ylabel(column)
    plt.grid(True, linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()
"""





import sqlite3
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

CHUNK_SIZE = 1000

DATABASES = [
    ("history_1.db", "red",     "БД 1"),
    ("history_2.db", "green",   "БД 2"),
    ("history_3.db", "blue",    "БД 3"),
    ("history_4.db", "black",   "БД 4"),
    ("history_5.db", "cyan",    "БД 5"),
    ("history_6.db", "magenta", "БД 6"),
    ("history_7.db", "yellow",  "БД 7"),
    ("history_8.db", "#481f01", "БД 8"),
]


def load_cost(db_path: str) -> np.ndarray:
    #Читает cost из таблицы history в порядке вставки (rowid).
    with sqlite3.connect(db_path) as conn:
        df = pd.read_sql_query(
            "SELECT is_correct FROM history ORDER BY rowid", conn
        )
    # выбрасываем возможные NULL и приводим к float
    return df["is_correct"].dropna().to_numpy(dtype=float)


def chunk_means(values: np.ndarray, size: int) -> np.ndarray:
    #Средние по последовательным кускам длины size (последний может быть короче).
    n = len(values)
    if n == 0:
        return np.array([])
    n_groups = (n + size - 1) // size
    means = np.empty(n_groups, dtype=float)
    for g in range(n_groups):
        chunk = values[g * size : (g + 1) * size]
        means[g] = chunk.mean()
    return means


def main():
    fig, ax = plt.subplots(figsize=(12, 6))

    for db_path, color, label in DATABASES:
        try:
            values = load_cost(db_path)
        except (sqlite3.Error, FileNotFoundError) as e:
            print(f"[пропуск] {db_path}: {e}")
            continue

        means = chunk_means(values, CHUNK_SIZE)
        if means.size == 0:
            print(f"[пусто] {db_path}")
            continue

        x = np.arange(1, means.size + 1)
        ax.scatter(
            x, means,
            s=25,
            color=color,
            label=f"{label} (n={values.size}, групп={means.size})"
        )

    ax.set_xlabel(f"Номер группы (по {CHUNK_SIZE} элементов)")
    ax.set_ylabel("Среднее значение корректноси")
    ax.set_title(f"Средние значения корректности по группам из {CHUNK_SIZE} элементов")
    ax.grid(True, alpha=0.3)
    ax.legend(title="Файл БД", fontsize=9)
    plt.tight_layout()
    plt.savefig("scatter_means.png", dpi=150)
    plt.show()


if __name__ == "__main__":
    main()