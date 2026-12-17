import random
import tkinter as tk


class PartOfSpeechApp:

    def __init__(self, root):
        self.root = root
        self.root.title("Анализ частей речи")
        self.root.geometry("620x520")
        self.root.resizable(False, False)
        self.root.configure(bg="#F5F6FA")

        # Начальные данные как на рисунке
        self.categories = [
            "сущ",
            "прил",
            "числ",
            "мест",
            "глаг",
            "нар",
            "прич",
            "деепр",
            "союз",
        ]
        self.values = [0, 0, 0, 0, 0, 0, 0, 0, 0]

        # Холст для всей отрисовки
        self.canvas = tk.Canvas(
            root, width=620, height=520, bg="#F5F6FA", highlightthickness=0
        )
        self.canvas.pack(fill="both", expand=True)

        self.draw_ui()

    def draw_rounded_rect(self, x1, y1, x2, y2, radius=25, **kwargs):
        """Рисует прямоугольник со скругленными углами."""
        points = [
            x1 + radius,
            y1,
            x1 + radius,
            y1,
            x2 - radius,
            y1,
            x2 - radius,
            y1,
            x2,
            y1,
            x2,
            y1 + radius,
            x2,
            y1 + radius,
            x2,
            y2 - radius,
            x2,
            y2 - radius,
            x2,
            y2,
            x2 - radius,
            y2,
            x2 - radius,
            y2,
            x1 + radius,
            y2,
            x1 + radius,
            y2,
            x1,
            y2,
            x1,
            y2 - radius,
            x1,
            y2 - radius,
            x1,
            y1 + radius,
            x1,
            y1 + radius,
            x1,
            y1,
        ]
        return self.canvas.create_polygon(points, **kwargs, smooth=True)

    def draw_ui(self):
        # Верхняя скругленная рамка для графика
        self.draw_rounded_rect(
            30, 25, 590, 380, radius=30, fill="#FFFFFF", outline="#2F3640", width=2
        )

        # Нижняя скругленная рамка для ввода слова
        self.draw_rounded_rect(
            30, 415, 590, 485, radius=25, fill="#FFFFFF", outline="#2F3640", width=2
        )

        # Текст "Введите слово:"
        self.canvas.create_text(
            55,
            450,
            text="Введите слово:",
            anchor="w",
            font=("Arial", 14, "bold"),
            fill="#2F3640",
        )

        # Поле ввода текста
        self.entry = tk.Entry(
            self.root,
            font=("Arial", 14),
            bd=0,
            bg="#FFFFFF",
            fg="#2F3640",
            insertbackground="#2F3640",
        )
        self.entry.place(x=215, y=435, width=345, height=28)
        self.entry.bind("<Return>", self.on_enter)

        # Линия подчеркивания под полем ввода (как на эскизе)
        self.canvas.create_line(215, 466, 560, 466, fill="#2F3640", width=2)

        # Отрисовка самой диаграммы
        self.draw_chart()

    def draw_chart(self):
        self.canvas.delete("chart_element")

        base_y = 290  # Уровень горизонтальной оси
        max_bar_height = 200  # Максимальная высота столбца (для 100%)
        start_x = 65
        step_x = 56
        bar_width = 28

        # Горизонтальная ось
        self.canvas.create_line(
            45,
            base_y,
            575,
            base_y,
            fill="#2F3640",
            width=2,
            tags="chart_element",
        )

        for i, (cat, val) in enumerate(zip(self.categories, self.values)):
            x1 = start_x + i * step_x
            x2 = x1 + bar_width
            bar_height = (val / 100) * max_bar_height
            y1 = base_y - bar_height

            # Столбец диаграммы (если 0%, рисуем тонкую полоску для наглядности)
            draw_y1 = y1 if val > 0 else base_y - 2
            self.canvas.create_rectangle(
                x1,
                draw_y1,
                x2,
                base_y,
                fill="#4A90E2",
                outline="#2F3640",
                width=1.5,
                tags="chart_element",
            )

            # Проценты над столбцом
            self.canvas.create_text(
                (x1 + x2) / 2,
                draw_y1 - 14,
                text=f"{val}%",
                font=("Arial", 10, "bold"),
                fill="#2F3640",
                tags="chart_element",
            )

            # Вертикальная подпись под осью
            self.canvas.create_text(
                (x1 + x2) / 2,
                base_y + 12,
                text=cat,
                angle=90,
                anchor="e",
                font=("Arial", 11),
                fill="#2F3640",
                tags="chart_element",
            )

    def on_enter(self, event):
        """Пример обновления графика при нажатии Enter после ввода слова."""
        word = self.entry.get().strip()
        if not word:
            return

        # Заглушка: генерирует случайное распределение, в сумме дающее 100%
        # Сюда можно подключить вашу логику/БД анализа слов
        raw = [random.randint(0, 10) for _ in self.categories]
        raw[random.randint(0, len(raw) - 1)] += 40
        total = sum(raw)
        self.values = [round(x * 100 / total) for x in raw]

        # Корректировка суммы ровно до 100%
        diff = 100 - sum(self.values)
        self.values[0] = max(0, self.values[0] + diff)

        self.draw_chart()


if __name__ == "__main__":
    root = tk.Tk()
    app = PartOfSpeechApp(root)
    root.mainloop()
