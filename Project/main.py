import math
import random
import tkinter as tk
import subprocess





a = " абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
alphabet = {}
for i in range(len(a)):
    alphabet[a[i]] = i/33

symb_to_num = lambda x : alphabet[x]

def word_to_vec(word):
    word = word.lower()
    word = word + (20 - len(word))*' '
    return list(map(symb_to_num, word))





class PartOfSpeechApp:
    def __init__(self, root):
        self.root = root
        self.root.title("Анализ частей речи")
        self.root.geometry("620x605")
        self.root.resizable(False, False)
        self.root.configure(bg="#F5F6FA")

        # Начальные данные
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

        # Диапазон логарифмической шкалы: [0.01, 10.0] (0 не включен)
        self.min_temp = 0.01
        self.max_temp = 10.0
        self.temperature = 1.0

        # Внутренняя линейная позиция ползунка от 0.0 до 1.0 (для T = 1.0 это 2/3 шкалы)
        initial_pos = math.log10(self.temperature / self.min_temp) / math.log10(
            self.max_temp / self.min_temp
        )
        self.slider_pos = tk.DoubleVar(value=initial_pos)

        # Холст для отрисовки
        self.canvas = tk.Canvas(
            root, width=620, height=605, bg="#F5F6FA", highlightthickness=0
        )
        self.canvas.pack(fill="both", expand=True)

        self.draw_ui()



    def slider_to_temp(self, pos):
        """Переводит линейную позицию ползунка [0..1] в логарифмическую температуру [0.01..10]."""
        ratio = self.max_temp / self.min_temp
        return self.min_temp * (ratio ** float(pos))



    def format_temp(self, temp):
        """Форматирует число:
        2 знака после запятой для малых значений,
        1 для средних,
        и округление до целых при больших
        """
        if temp < 0.1:
            return f"{temp:.2f}"
        elif temp < 1:
            return f"{temp:.1f}"
        else:
            return f"{temp:.0f}"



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
        # 1. Верхняя скругленная рамка для графика
        self.draw_rounded_rect(
            30, 25, 590, 380, radius=30, fill="#FFFFFF", outline="#2F3640", width=2
        )

        # 2. Средняя скругленная рамка для логарифмического ползунка температуры
        self.draw_rounded_rect(
            30, 405, 590, 480, radius=25, fill="#FFFFFF", outline="#2F3640", width=2
        )

        self.canvas.create_text(
            55,
            436,
            text="Температура:",
            anchor="w",
            font=("Arial", 13, "bold"),
            fill="#2F3640",
        )

        slider_x = 195
        slider_w = 295

        # Ползунок температуры (линейная база [0..1] -> логарифмическое значение)
        self.temp_slider = tk.Scale(
            self.root,
            from_=0.0,
            to=1.0,
            resolution=0.002,
            orient="horizontal",
            variable=self.slider_pos,
            command=self.on_temp_change,
            showvalue=False,
            bg="#FFFFFF",
            fg="#2F3640",
            troughcolor="#DCE1E8",
            activebackground="#4A90E2",
            highlightthickness=0,
            bd=0,
            sliderrelief="flat",
        )
        self.temp_slider.place(x=slider_x, y=422, width=slider_w, height=22)

        # Опорные деления логарифмической шкалы под ползунком
        ticks = [(0.0, "0.01"), (1 / 3, "0.1"), (2 / 3, "1"), (1.0, "10")]
        pad = 8  # отступ бегунка по краям tk.Scale
        usable_w = slider_w - 2 * pad
        for frac, label in ticks:
            tx = slider_x + pad + frac * usable_w
            self.canvas.create_line(tx, 446, tx, 451, fill="#7F8FA6", width=1.5)
            self.canvas.create_text(
                tx,
                461,
                text=label,
                font=("Arial", 9),
                fill="#7F8FA6",
            )

        # Отображение текущего значения температуры справа от ползунка
        self.temp_label_id = self.canvas.create_text(
            562,
            436,
            text=self.format_temp(self.temperature),
            anchor="e",
            font=("Arial", 13, "bold"),
            fill="#4A90E2",
        )

        # 3. Нижняя скругленная рамка для ввода слова
        self.draw_rounded_rect(
            30, 500, 590, 570, radius=25, fill="#FFFFFF", outline="#2F3640", width=2
        )

        self.canvas.create_text(
            55,
            535,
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
        self.entry.place(x=215, y=520, width=345, height=28)
        self.entry.bind("<Return>", self.on_enter)

        # Линия подчеркивания под полем ввода
        self.canvas.create_line(215, 551, 560, 551, fill="#2F3640", width=2)

        # Отрисовка самой диаграммы
        self.draw_chart()



    def on_temp_change(self, pos):
        """Пересчитывает температуру по логарифмической шкале и обновляет подпись."""
        self.temperature = self.slider_to_temp(pos)
        self.canvas.itemconfigure(
            self.temp_label_id, text=self.format_temp(self.temperature)
        )



    def draw_chart(self):
        self.canvas.delete("chart_element")

        base_y = 290
        max_bar_height = 200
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

            self.canvas.create_text(
                (x1 + x2) / 2,
                draw_y1 - 14,
                text=f"{val}%",
                font=("Arial", 10, "bold"),
                fill="#2F3640",
                tags="chart_element",
            )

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
        """Обновляет график с учетом выбранной температуры."""
        word = self.entry.get().strip()
        if not word:
            return

        word = word_to_vec(word)

        try:
            file = open("нейронка/x64/Debug/python_out.txt", 'x')
        except FileExistsError:
            file = open("нейронка/x64/Debug/python_out.txt", 'w')

        file.write(str(self.temperature) + '\n')
        for x in word:
            file.write(str(x) + '\n')

        file.close()


        output = subprocess.run(["нейронка/x64/Debug/нейронка.exe", "1"])
        print("result code:", output)

        file = open("нейронка/x64/Debug/cpp_ans.txt", 'r')
        self.values = []

        for line in file:
            self.values.append(float(line))

        self.draw_chart()





if __name__ == "__main__":
    root = tk.Tk()
    app = PartOfSpeechApp(root)
    root.mainloop()
