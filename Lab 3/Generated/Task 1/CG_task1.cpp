#include <iostream>
#include <string>
#include <algorithm>
#include <random>
#include <windows.h>
#include <locale>

using namespace std;

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "");

    wstring original, word;

    wcout << L"Введите слово: ";
    wcin >> original;

    random_device rd;
    mt19937 gen(rd());

    int count = 0;

    do {
        word = original;
        shuffle(word.begin(), word.end(), gen);

        wcout << word << endl;
        count++;

    } while (word != original);

    wcout << count << L" попыток" << endl;

    return 0;
}

// Единственный нормально работает с русскими строками