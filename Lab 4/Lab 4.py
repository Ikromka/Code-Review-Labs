# TO FIX
# - Привести имена функций, методов и переменных к snake_case.
# - Импортировать модуль random, а не отдельную функцию randint.
# - Добавить аннотации типов и Google-style docstrings.
# - Не перекрывать встроенные функции min и max именами аргументов.
# - Исправить опечатку user_choise.
# - Использовать явные проверки None и лаконичные проверки контейнеров.
# - Ограничить длину строк 90 символами.
# - Использовать единый стиль кавычек.
# - Добавить пробелы вокруг операторов и после запятых.
# - Вынести строки меню в константы.
# - Запускать меню только при непосредственном запуске файла.
#
# import tkinter as tk
# from random import randint
#
#
# def StrInput(message):
#     while True:
#         user_input = input(message)
#         if user_input == '':
#             print('\nВы ввели пустую строку!\n')
#             continue
#         break
#     return user_input
#
#
# def IntInput(message, min=None, max=None):
#     while True:
#         try:
#             user_input = int(input(message))
#         except ValueError:
#             print('\nВы ввели не число!\n')
#             continue
#         if not(max is None):
#             if max < user_input:
#                 print(f'\nЧисло не может быть больше {max}!\n')
#                 continue
#         if not(min is None):
#             if user_input < min:
#                 print(f'\nЧисло не может быть меньше {min}!\n')
#                 continue
#         break
#     return user_input
#
#
# def ChooseOption(message, options_amount, from_zero=False):
#     while True:
#         try:
#             user_choise = int(input(message))
#         except ValueError:
#             print('\nВы ввели не число!\n')
#             continue
#         if not(1-from_zero <= user_choise <= options_amount-from_zero):
#             print(f'\nОпции с номером {user_choise} не существует!\n')
#             continue
#         break
#     return user_choise
#
#
# class Child:
#     def __init__(self, name, age, is_calm=False, is_fed=False):
#         self.name = name
#         self.age = age
#         self.is_calm = is_calm
#         self.is_fed = is_fed
#
#     def GetInfo(self):
#         calm_state = 'спокоен' if self.is_calm else 'расстроен'
#         hunger_state = 'сыт' if self.is_fed else 'голоден'
#         print(
#             f'Имя: {self.name}, возраст: {self.age}, '
#             f'состояние: {calm_state}, {hunger_state}.'
#         )
#
#
# class Parent:
#     def __init__(self, name, age):
#         self.name = name
#         self.age = age
#         self.children = []
#
#     def AddChild(self, child):
#         if self.age - child.age < 16:
#             print(
#                 f'Родитель {self.name} слишком молод для ребёнка '
#                 f'{child.name}!'
#             )
#             return
#         self.children.append(child)
#
#     def GetInfo(self):
#         print(
#             f'Имя: {self.name}, возраст: {self.age}, '
#             f'количество детей: {len(self.children)}.'
#         )
#
#     def CalmChild(self, child_number):
#         child = self.children[child_number]
#         child.is_calm = True
#         print(f'{self.name} успокоил(а) ребёнка {child.name}.')
#
#     def FeedChild(self, child_number):
#         child = self.children[child_number]
#         child.is_fed = True
#         print(f'{self.name} покормил(а) ребёнка {child.name}.')
#
#
# def Task1():
#     parents_amount = IntInput('Введите количество родителей: ', min=1)
#     parents = []
#
#     for i in range(parents_amount):
#         print(f'\nРодитель №{i+1}')
#         parent_name = StrInput('Введите имя: ')
#         parent_age = IntInput('Введите возраст: ', min=18)
#         parent = Parent(parent_name, parent_age)
#
#         children_amount = IntInput('Введите количество детей: ', min=0)
#         for j in range(children_amount):
#             print(f'\nРебёнок №{j+1}')
#             child_name = StrInput('Введите имя: ')
#             child_age = IntInput('Введите возраст: ', min=0)
#             parent.AddChild(Child(child_name, child_age))
#
#         parents.append(parent)
#
#     parent_menu = '''
# Выберите действие:
# 1 - Информация о родителе
# 2 - Информация о детях родителя
# 3 - Выполнить действие с ребёнком
# 4 - Выход
# :'''
#
#     while True:
#         user_choise = ChooseOption(parent_menu, 4)
#         if user_choise == 4:
#             break
#
#         parent_number = (
#             IntInput(
#                 'Введите номер родителя: ',
#                 min=1,
#                 max=len(parents)
#             ) - 1
#         )
#         parent = parents[parent_number]
#
#         if user_choise == 1:
#             parent.GetInfo()
#
#         elif user_choise == 2:
#             if len(parent.children) == 0:
#                 print('\nУ этого родителя нет детей.')
#                 continue
#             for i, child in enumerate(parent.children):
#                 print(f'{i+1}. ', end='')
#                 child.GetInfo()
#
#         elif user_choise == 3:
#             if len(parent.children) == 0:
#                 print('\nУ этого родителя нет детей.')
#                 continue
#
#             child_number = (
#                 IntInput(
#                     'Введите номер ребёнка: ',
#                     min=1,
#                     max=len(parent.children)
#                 ) - 1
#             )
#
#             action = ChooseOption(
#                 '\nВыберите действие:\n'
#                 '1 - Успокоить\n'
#                 '2 - Покормить\n:',
#                 2
#             )
#             if action == 1:
#                 parent.CalmChild(child_number)
#             else:
#                 parent.FeedChild(child_number)
#
#
# class TestProgram:
#     def __init__(self):
#         self.window = tk.Tk()
#         self.window.title('Тест по таблице умножения')
#         self.window.geometry('430x350')
#         self.questions = []
#         self.answers = []
#         self.answer_labels = []
#
#         title = tk.Label(
#             self.window,
#             text='Ответьте на пять вопросов',
#             font=('Arial', 15)
#         )
#         title.pack(pady=10)
#
#         for i in range(5):
#             first_number = randint(2, 10)
#             second_number = randint(2, 10)
#             self.questions.append(first_number * second_number)
#
#             question_frame = tk.Frame(self.window)
#             question_frame.pack(pady=5)
#
#             question = tk.Label(
#                 question_frame,
#                 text=f'{i+1}. {first_number} × {second_number} =',
#                 width=16,
#                 anchor='e',
#                 font=('Arial', 12)
#             )
#             question.pack(side='left')
#
#             answer = tk.Entry(
#                 question_frame,
#                 width=10,
#                 font=('Arial', 12)
#             )
#             answer.pack(side='left', padx=5)
#             self.answers.append(answer)
#
#             answer_label = tk.Label(
#                 question_frame,
#                 text='',
#                 width=12,
#                 anchor='w',
#                 font=('Arial', 10)
#             )
#             answer_label.pack(side='left')
#             self.answer_labels.append(answer_label)
#
#         check_button = tk.Button(
#             self.window,
#             text='Проверка',
#             command=self.CheckAnswers,
#             font=('Arial', 12)
#         )
#         check_button.pack(pady=10)
#
#         self.result_label = tk.Label(
#             self.window,
#             text='',
#             font=('Arial', 12, 'bold')
#         )
#         self.result_label.pack()
#
#     def CheckAnswers(self):
#         correct_answers = 0
#
#         for i in range(5):
#             if self.answers[i].get() == str(self.questions[i]):
#                 correct_answers += 1
#                 self.answers[i].config(bg='white')
#                 self.answer_labels[i].config(
#                     text='Верно',
#                     fg='green'
#                 )
#             else:
#                 self.answers[i].config(bg='#ffb3b3')
#                 self.answer_labels[i].config(
#                     text=f'Ответ: {self.questions[i]}',
#                     fg='red'
#                 )
#
#         self.result_label.config(
#             text=f'Правильных ответов: {correct_answers} из 5'
#         )
#
#     def Start(self):
#         self.window.mainloop()
#
#
# def Task2():
#     test_program = TestProgram()
#     test_program.Start()
#
#
# menu_options = '''
# Выберите задание из списка:
# 1 - Родитель и ребёнок
# 2 - Тест по таблице умножения
# 0 - ВЫХОД
# :'''
#
# tasks = [Task1, Task2]
#
#
# def Menu():
#     while True:
#         user_choise = ChooseOption(
#             message=menu_options,
#             options_amount=3,
#             from_zero=True
#         )
#         if user_choise == 0:
#             break
#         tasks[user_choise-1]()
#
#
# Menu()

import random
import tkinter as tk


PARENT_MENU = """
Выберите действие:
1 - Информация о родителе
2 - Информация о детях родителя
3 - Выполнить действие с ребёнком
4 - Выход
:"""
CHILD_ACTION_MENU = """
Выберите действие:
1 - Успокоить
2 - Покормить
:"""
MAIN_MENU = """
Выберите задание из списка:
1 - Родитель и ребёнок
2 - Тест по таблице умножения
0 - ВЫХОД
:"""
QUESTIONS_AMOUNT = 5


def string_input(message: str) -> str:
    """Запрашивает у пользователя непустую строку.

    Args:
        message: Текст приглашения ко вводу.

    Returns:
        Введённую непустую строку.
    """
    while True:
        user_input = input(message)
        if user_input:
            return user_input
        print("\nВы ввели пустую строку!\n")


def integer_input(
    message: str,
    minimum: int | None = None,
    maximum: int | None = None,
) -> int:
    """Запрашивает целое число в заданном диапазоне.

    Args:
        message: Текст приглашения ко вводу.
        minimum: Минимальное допустимое значение.
        maximum: Максимальное допустимое значение.

    Returns:
        Проверенное целое число.
    """
    while True:
        try:
            user_input = int(input(message))
        except ValueError:
            print("\nВы ввели не число!\n")
            continue

        if maximum is not None and user_input > maximum:
            print(f"\nЧисло не может быть больше {maximum}!\n")
            continue
        if minimum is not None and user_input < minimum:
            print(f"\nЧисло не может быть меньше {minimum}!\n")
            continue
        return user_input


def choose_option(
    message: str,
    options_amount: int,
    from_zero: bool = False,
) -> int:
    """Запрашивает номер существующего пункта меню.

    Args:
        message: Текст меню.
        options_amount: Количество доступных номеров.
        from_zero: Начинается ли нумерация с нуля.

    Returns:
        Номер выбранного пункта.
    """
    minimum = 0 if from_zero else 1
    maximum = options_amount - 1 if from_zero else options_amount

    while True:
        user_choice = integer_input(message)
        if minimum <= user_choice <= maximum:
            return user_choice
        print(f"\nОпции с номером {user_choice} не существует!\n")


class Child:
    """Хранит сведения о ребёнке и его состоянии."""

    def __init__(
        self,
        name: str,
        age: int,
        is_calm: bool = False,
        is_fed: bool = False,
    ) -> None:
        """Создаёт объект ребёнка.

        Args:
            name: Имя ребёнка.
            age: Возраст ребёнка.
            is_calm: Спокоен ли ребёнок.
            is_fed: Сыт ли ребёнок.
        """
        self.name = name
        self.age = age
        self.is_calm = is_calm
        self.is_fed = is_fed

    def get_info(self) -> None:
        """Выводит сведения о ребёнке."""
        calm_state = "спокоен" if self.is_calm else "расстроен"
        hunger_state = "сыт" if self.is_fed else "голоден"
        print(
            f"Имя: {self.name}, возраст: {self.age}, "
            f"состояние: {calm_state}, {hunger_state}."
        )


class Parent:
    """Хранит сведения о родителе и его детях."""

    def __init__(self, name: str, age: int) -> None:
        """Создаёт объект родителя.

        Args:
            name: Имя родителя.
            age: Возраст родителя.
        """
        self.name = name
        self.age = age
        self.children: list[Child] = []

    def add_child(self, child: Child) -> None:
        """Добавляет ребёнка, если разница в возрасте допустима.

        Args:
            child: Добавляемый ребёнок.
        """
        if self.age - child.age < 16:
            print(
                f"Родитель {self.name} слишком молод для ребёнка "
                f"{child.name}!"
            )
            return
        self.children.append(child)

    def get_info(self) -> None:
        """Выводит сведения о родителе."""
        print(
            f"Имя: {self.name}, возраст: {self.age}, "
            f"количество детей: {len(self.children)}."
        )

    def calm_child(self, child_number: int) -> None:
        """Успокаивает выбранного ребёнка.

        Args:
            child_number: Индекс ребёнка в списке.
        """
        child = self.children[child_number]
        child.is_calm = True
        print(f"{self.name} успокоил(а) ребёнка {child.name}.")

    def feed_child(self, child_number: int) -> None:
        """Кормит выбранного ребёнка.

        Args:
            child_number: Индекс ребёнка в списке.
        """
        child = self.children[child_number]
        child.is_fed = True
        print(f"{self.name} покормил(а) ребёнка {child.name}.")


def create_parents() -> list[Parent]:
    """Запрашивает сведения о родителях и детях.

    Returns:
        Список созданных родителей.
    """
    parents_amount = integer_input(
        "Введите количество родителей: ",
        minimum=1,
    )
    parents: list[Parent] = []

    for parent_index in range(parents_amount):
        print(f"\nРодитель №{parent_index + 1}")
        parent = Parent(
            name=string_input("Введите имя: "),
            age=integer_input("Введите возраст: ", minimum=18),
        )

        children_amount = integer_input(
            "Введите количество детей: ",
            minimum=0,
        )
        for child_index in range(children_amount):
            print(f"\nРебёнок №{child_index + 1}")
            child = Child(
                name=string_input("Введите имя: "),
                age=integer_input("Введите возраст: ", minimum=0),
            )
            parent.add_child(child)

        parents.append(parent)

    return parents


def show_children(parent: Parent) -> None:
    """Выводит сведения обо всех детях родителя.

    Args:
        parent: Выбранный родитель.
    """
    if not parent.children:
        print("\nУ этого родителя нет детей.")
        return

    for number, child in enumerate(parent.children, start=1):
        print(f"{number}. ", end="")
        child.get_info()


def interact_with_child(parent: Parent) -> None:
    """Выполняет выбранное действие с ребёнком.

    Args:
        parent: Родитель выбранного ребёнка.
    """
    if not parent.children:
        print("\nУ этого родителя нет детей.")
        return

    child_number = integer_input(
        "Введите номер ребёнка: ",
        minimum=1,
        maximum=len(parent.children),
    ) - 1
    action = choose_option(CHILD_ACTION_MENU, options_amount=2)

    if action == 1:
        parent.calm_child(child_number)
    else:
        parent.feed_child(child_number)


def task_1() -> None:
    """Запускает работу с родителями и детьми."""
    parents = create_parents()

    while True:
        user_choice = choose_option(PARENT_MENU, options_amount=4)
        if user_choice == 4:
            return

        parent_number = integer_input(
            "Введите номер родителя: ",
            minimum=1,
            maximum=len(parents),
        ) - 1
        parent = parents[parent_number]

        if user_choice == 1:
            parent.get_info()
        elif user_choice == 2:
            show_children(parent)
        else:
            interact_with_child(parent)


class TestProgram:
    """Создаёт графический тест по таблице умножения."""

    def __init__(self) -> None:
        """Создаёт окно, вопросы и элементы для ввода ответов."""
        self.window = tk.Tk()
        self.window.title("Тест по таблице умножения")
        self.window.geometry("430x350")
        self.questions: list[int] = []
        self.answers: list[tk.Entry] = []
        self.answer_labels: list[tk.Label] = []

        title = tk.Label(
            self.window,
            text="Ответьте на пять вопросов",
            font=("Arial", 15),
        )
        title.pack(pady=10)

        for index in range(QUESTIONS_AMOUNT):
            self._add_question(index)

        check_button = tk.Button(
            self.window,
            text="Проверка",
            command=self.check_answers,
            font=("Arial", 12),
        )
        check_button.pack(pady=10)

        self.result_label = tk.Label(
            self.window,
            text="",
            font=("Arial", 12, "bold"),
        )
        self.result_label.pack()

    def _add_question(self, index: int) -> None:
        """Добавляет строку с примером и полем ответа.

        Args:
            index: Индекс вопроса.
        """
        first_number = random.randint(2, 10)
        second_number = random.randint(2, 10)
        self.questions.append(first_number * second_number)

        question_frame = tk.Frame(self.window)
        question_frame.pack(pady=5)

        question = tk.Label(
            question_frame,
            text=f"{index + 1}. {first_number} × {second_number} =",
            width=16,
            anchor="e",
            font=("Arial", 12),
        )
        question.pack(side="left")

        answer = tk.Entry(
            question_frame,
            width=10,
            font=("Arial", 12),
        )
        answer.pack(side="left", padx=5)
        self.answers.append(answer)

        answer_label = tk.Label(
            question_frame,
            text="",
            width=12,
            anchor="w",
            font=("Arial", 10),
        )
        answer_label.pack(side="left")
        self.answer_labels.append(answer_label)

    def check_answers(self) -> None:
        """Проверяет ответы и отображает результат теста."""
        correct_answers = 0

        for expected, answer, label in zip(
            self.questions,
            self.answers,
            self.answer_labels,
        ):
            if answer.get().strip() == str(expected):
                correct_answers += 1
                answer.config(bg="white")
                label.config(text="Верно", fg="green")
            else:
                answer.config(bg="#ffb3b3")
                label.config(text=f"Ответ: {expected}", fg="red")

        self.result_label.config(
            text=(
                f"Правильных ответов: {correct_answers} "
                f"из {QUESTIONS_AMOUNT}"
            )
        )

    def start(self) -> None:
        """Запускает цикл обработки событий графического окна."""
        self.window.mainloop()


def task_2() -> None:
    """Запускает графический тест по таблице умножения."""
    test_program = TestProgram()
    test_program.start()


TASKS = [task_1, task_2]


def menu() -> None:
    """Показывает главное меню и запускает выбранное задание."""
    while True:
        user_choice = choose_option(
            message=MAIN_MENU,
            options_amount=3,
            from_zero=True,
        )
        if user_choice == 0:
            return
        TASKS[user_choice - 1]()


if __name__ == "__main__":
    menu()
