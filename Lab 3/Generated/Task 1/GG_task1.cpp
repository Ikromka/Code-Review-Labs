#include <iostream>
#include <string>
#include <algorithm>
#include <random>

int main() {
    // Настройка локализации для корректного вывода на русском языке
    std::setlocale(LC_ALL, "Russian");

    std::string original;
    std::cout << "Введите слово: ";
    std::cin >> original;

    // Инициализация генератора случайных чисел
    std::random_device rd;
    std::mt19937 g(rd());

    std::string current = original;
    int attempts = 0;

    // Цикл выполняется, пока переставленное слово не совпадет с исходным
    do {
        std::shuffle(current.begin(), current.end(), g);
        std::cout << current << std::endl;
        attempts++;
    } while (current != original);

    std::cout << attempts << " попыток" << std::endl;

    return 0;
}
