#include <iostream>
#include <string>
#include <random>
#include <algorithm>
#include <chrono>

int main() {
    setlocale(LC_ALL, "Russian");
    
    std::string original_word;
    std::cout << "Введите слово: ";
    std::cin >> original_word;
    
    std::string shuffled_word = original_word;
    int attempts = 0;
    
    // Инициализация генератора случайных чисел
    std::random_device rd;
    std::mt19937 gen(rd());
    
    do {
        // Перемешиваем буквы в случайном порядке
        std::shuffle(shuffled_word.begin(), shuffled_word.end(), gen);
        attempts++;
        std::cout << shuffled_word << std::endl;
        
    } while (shuffled_word != original_word);
    
    std::cout << attempts << " попыток" << std::endl;
    
    return 0;
}