# TO FIX
# - Привести имена функций и переменных к snake_case.
# - Удалить неиспользуемый импорт randint и упорядочить импорты.
# - Импортировать модули, а не отдельные классы.
# - Добавить аннотации типов и Google-style docstrings.
# - Исправить проверку allowed_walues: проверять user_input, а не message.
# - Исправить lower_result: сохранять результат метода lower().
# - Не перекрывать встроенные функции min и max именами аргументов.
# - Исправить опечатки allowed_walues, user_choise и coutry.
# - Ограничить длину строк 90 символами.
# - Добавить проверку формата заказа и защиту от деления на ноль.
# - Использовать единый стиль кавычек и явные проверки None.
# - Запускать меню только при непосредственном запуске файла.
#
# Исходный код:
#
# from collections import defaultdict
# from random import randint
# import zipfile
# import os
# from collections import Counter
#
# def StrInput(message, allowed_walues=None, lower_result=False):
#     while True:
#         user_input = input(message)
#         if user_input == '':
#             print('\nВы ввели пустую строку!\n')
#             continue
#         elif not(allowed_walues is None) and not(message in allowed_walues):
#             print('\nВведённое значение не допустимо!\n')
#             continue
#         break
#     if lower_result:
#         user_input.lower()
#     return user_input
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
# def Task1():
#     k = IntInput('Введите число стран:\n')
#     print('Введите данные в формате: Страна Город1 Город2 ...')
#     cities: dict[str, str] = {}
#     for i in range(k):
#         currentString = StrInput(f'{i+1} страна: ')
#         countryAndCities = currentString.split()
#         coutry = countryAndCities[0]
#         for city in countryAndCities[1:]:
#             cities[city] = coutry
#     print(cities)
#     for i in range(3):
#         print('Введите названия 3-ёх городов:')
#         soughtCity = StrInput(f'{i+1} город: ')
#         if (soughtCity in cities):
#             print(
#                 f'Город {soughtCity} расположен в стране '
#                 f'{cities[soughtCity]}.'
#             )
#         else:
#             print(f'По городу {soughtCity} данных нет.')
#
# def Task2():
#     n = IntInput('Введите кол-во заказов: ')
#     orders = defaultdict(lambda: defaultdict(int))
#
#     for i in range(n):
#         data = input(f'{i+1} заказ: ').split()
#         customer, pizza, count = data[0], data[1], int(data[2])
#         orders[customer][pizza] += count
#
#     for customer in sorted(orders.keys()):
#         print(f'{customer}:')
#         for pizza in sorted(orders[customer].keys()):
#             print(f'\t{pizza}: {orders[customer][pizza]}')
#
# def Task3():
#     n = IntInput('Введите максимальное число: ', min=1)
#
#     possible_numbers = set(range(1, n + 1))
#
#     while True:
#         guess_input = input(
#             '\nНужное число есть среди вот этих чисел: '
#         )
#
#         if guess_input.lower() == 'помогите!':
#             if possible_numbers:
#                 sorted_numbers = sorted(possible_numbers)
#                 print(
#                     f'\nИван мог загадать следующие числа: '
#                     f'{" ".join(map(str, sorted_numbers))}'
#                 )
#             else:
#                 print('\nНет возможных чисел!')
#             break
#
#         try:
#             guess_numbers = set(map(int, guess_input.split()))
#         except ValueError:
#             print(
#                 '\nНедопустимый ответ!\nВведите набор целых чисел '
#                 'или слово "Помогите!"'
#             )
#             continue
#
#         answer = input('Ответ Ивана: ')
#         if not(answer.lower() in {'да','нет'}):
#             print('\nВведите "Да" или "Нет"!\n')
#             continue
#
#         if answer.lower() == 'да':
#             possible_numbers &= guess_numbers
#         else:
#             possible_numbers -= guess_numbers
#
#         if len(possible_numbers) == 1:
#             print(
#                 f'\nСергей угадал число! '
#                 f'Это число {possible_numbers.pop()}'
#             )
#             break
#
# def Task4():
#     zip_filename = "voyna-i-mir.zip"
#     text_filename = "voyna-i-mir.txt"
#     output_filename = "letter_statistics.txt"
#
#     with zipfile.ZipFile(zip_filename, 'r') as zip_ref:
#         zip_ref.extract(text_filename)
#         actual_filename = text_filename
#
#     letter_counter = Counter()
#     total_letters = 0
#
#     with open(actual_filename, 'r', encoding='utf-8') as file:
#         for line in file:
#             for char in line:
#                 if char in (
#                     'абвгдеёжзийклмнопрстуфхцчшщъыьэюя'
#                     'АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ'
#                     'ABCDEFGHIJKLMNOPQRSTUVWXYZ'
#                     'abcdefghijklmnopqrstuvwxyz'
#                 ):
#                     letter_counter[char] += 1
#                     total_letters += 1
#
#     with open(output_filename, 'w', encoding='utf-8') as output_file:
#         for letter, count in letter_counter.most_common():
#             frequency = count / total_letters
#             output_file.write(f"{letter} {frequency}\n")
#
#     os.remove(actual_filename)
#
#     print(f"Статистика сохранена в файл: {output_filename}")
#
#
# def Task5():
#     pass
#
# menu_options = '''
# Выберите задание из списка:
# 1 - Города
# 2 - Пиццерия
# 3 - Угадайка
# 4 - Война и мир
# 5 - WIP
# 0 - ВЫХОД
# :'''
#
# tasks = [Task1, Task2, Task3, Task4, Task5]
#
# def Menu():
#     while True:
#         user_choise = ChooseOption(
#             message=menu_options,
#             options_amount=6,
#             from_zero=True
#         )
#         if user_choise == 0:
#             break
#         tasks[user_choise-1]()
#
# Menu()

import collections
import os
import string
import zipfile


RUSSIAN_LETTERS = (
    "абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
    "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
)
ALLOWED_LETTERS = frozenset(RUSSIAN_LETTERS + string.ascii_letters)
MENU_OPTIONS = """
Выберите задание из списка:
1 - Города
2 - Пиццерия
3 - Угадайка
4 - Война и мир
5 - WIP
0 - ВЫХОД
:"""


def string_input(
    message: str,
    allowed_values: set[str] | None = None,
    lower_result: bool = False,
) -> str:
    """Запрашивает у пользователя непустую строку.

    Args:
        message: Текст приглашения ко вводу.
        allowed_values: Допустимые значения или None без ограничения.
        lower_result: Нужно ли вернуть строку в нижнем регистре.

    Returns:
        Проверенную строку пользователя.
    """
    while True:
        user_input = input(message)
        if not user_input:
            print("\nВы ввели пустую строку!\n")
            continue
        if allowed_values is not None and user_input.lower() not in allowed_values:
            print("\nВведённое значение недопустимо!\n")
            continue
        return user_input.lower() if lower_result else user_input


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


def task_1() -> None:
    """Определяет страну по введённому названию города."""
    countries_amount = integer_input("Введите число стран:\n", minimum=0)
    print("Введите данные в формате: Страна Город1 Город2 ...")
    city_to_country: dict[str, str] = {}

    for index in range(countries_amount):
        country_and_cities = string_input(f"{index + 1} страна: ").split()
        country = country_and_cities[0]
        for city in country_and_cities[1:]:
            city_to_country[city] = country

    for index in range(3):
        sought_city = string_input(f"{index + 1} город: ")
        country = city_to_country.get(sought_city)
        if country is not None:
            print(f"Город {sought_city} расположен в стране {country}.")
        else:
            print(f"По городу {sought_city} данных нет.")


def read_order(order_number: int) -> tuple[str, str, int]:
    """Запрашивает и проверяет данные одного заказа.

    Args:
        order_number: Порядковый номер заказа.

    Returns:
        Имя покупателя, название пиццы и количество.
    """
    while True:
        data = input(f"{order_number} заказ: ").split()
        if len(data) != 3:
            print("Введите данные в формате: Покупатель Пицца Количество.")
            continue

        customer, pizza, count_text = data
        try:
            count = int(count_text)
        except ValueError:
            print("Количество должно быть целым числом.")
            continue

        if count < 1:
            print("Количество должно быть положительным.")
            continue
        return customer, pizza, count


def task_2() -> None:
    """Суммирует заказы каждого покупателя по видам пиццы."""
    orders_amount = integer_input(
        "Введите количество заказов: ",
        minimum=0,
    )
    orders: dict[str, dict[str, int]] = collections.defaultdict(
        lambda: collections.defaultdict(int)
    )

    for index in range(orders_amount):
        customer, pizza, count = read_order(index + 1)
        orders[customer][pizza] += count

    for customer in sorted(orders):
        print(f"{customer}:")
        for pizza in sorted(orders[customer]):
            print(f"\t{pizza}: {orders[customer][pizza]}")


def task_3() -> None:
    """Сужает множество возможных чисел по ответам Ивана."""
    maximum_number = integer_input(
        "Введите максимальное число: ",
        minimum=1,
    )
    possible_numbers = set(range(1, maximum_number + 1))

    while True:
        guess_input = input(
            "\nНужное число есть среди вот этих чисел: "
        ).strip()

        if guess_input.lower() == "помогите!":
            numbers = " ".join(map(str, sorted(possible_numbers)))
            if numbers:
                print(f"\nИван мог загадать следующие числа: {numbers}")
            else:
                print("\nНет возможных чисел!")
            return

        try:
            guess_numbers = set(map(int, guess_input.split()))
        except ValueError:
            print(
                "\nНедопустимый ответ!\nВведите набор целых чисел "
                'или слово "Помогите!"'
            )
            continue

        answer = string_input(
            "Ответ Ивана: ",
            allowed_values={"да", "нет"},
            lower_result=True,
        )
        if answer == "да":
            possible_numbers &= guess_numbers
        else:
            possible_numbers -= guess_numbers

        if len(possible_numbers) == 1:
            guessed_number = next(iter(possible_numbers))
            print(f"\nСергей угадал число! Это число {guessed_number}")
            return


def task_4() -> None:
    """Сохраняет частоты букв из текста, находящегося в ZIP-архиве."""
    zip_filename = "voyna-i-mir.zip"
    text_filename = "voyna-i-mir.txt"
    output_filename = "letter_statistics.txt"

    with zipfile.ZipFile(zip_filename, "r") as zip_file:
        zip_file.extract(text_filename)

    letter_counter: collections.Counter[str] = collections.Counter()
    total_letters = 0

    try:
        with open(text_filename, "r", encoding="utf-8") as text_file:
            for line in text_file:
                for character in line:
                    if character in ALLOWED_LETTERS:
                        letter_counter[character] += 1
                        total_letters += 1
    finally:
        os.remove(text_filename)

    with open(output_filename, "w", encoding="utf-8") as output_file:
        if total_letters:
            for letter, count in letter_counter.most_common():
                frequency = count / total_letters
                output_file.write(f"{letter} {frequency}\n")

    print(f"Статистика сохранена в файл: {output_filename}")


def task_5() -> None:
    """Оставляет место для пятого задания."""
    print("Задание 5 пока не реализовано.")


TASKS = [task_1, task_2, task_3, task_4, task_5]


def menu() -> None:
    """Показывает меню и запускает выбранное задание."""
    while True:
        user_choice = choose_option(
            message=MENU_OPTIONS,
            options_amount=6,
            from_zero=True,
        )
        if user_choice == 0:
            return
        TASKS[user_choice - 1]()


if __name__ == "__main__":
    menu()
