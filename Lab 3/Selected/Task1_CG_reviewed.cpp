// TO FIX
// - вынести алгоритм из функции main.
// - проверять корректность введённого слова.
// - использовать более подходящий тип счётчика.
// - несоответствие имён стандарту.
// - добавить XML-документацию к функции.
//
// #include <iostream>
// #include <string>
// #include <algorithm>
// #include <random>
// #include <locale>
// 
// using namespace std;
// 
// int main() {
//     setlocale(LC_ALL, "");
// 
//     wstring original, word;
// 
//     wcout << L"Введите слово: ";
//     wcin >> original;
// 
//     random_device rd;
//     mt19937 gen(rd());
// 
//     int count = 0;
// 
//     do {
//         word = original;
//         shuffle(word.begin(), word.end(), gen);
// 
//         wcout << word << endl;
//         count++;
// 
//     } while (word != original);
// 
//     wcout << count << L" попыток" << endl;
// 
//     return 0;
// }

#include <algorithm>
#include <clocale>
#include <iostream>
#include <random>
#include <string>
#include <windows.h>

using namespace std;

/// <summary>
/// Перемешивает буквы слова до повторного получения исходного слова.
/// Каждая полученная перестановка выводится на экран.
/// </summary>
/// <param name="_OriginalWord">Исходное слово.</param>
/// <param name="_Generator">Генератор случайных чисел.</param>
/// <returns>Количество выведенных перестановок.</returns>
inline size_t ShuffleUntilOriginal(const wstring& _OriginalWord, mt19937& _Generator) {
    wstring CurrentWord;
    size_t AttemptCount = 0;

    do {
        CurrentWord = _OriginalWord;
        shuffle(CurrentWord.begin(), CurrentWord.end(), _Generator);
        wcout << CurrentWord << '\n';
        ++AttemptCount;
    } while (CurrentWord != _OriginalWord);

    return AttemptCount;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "");

    wstring OriginalWord;
    wcout << L"Введите слово: ";
    wcin >> OriginalWord;
    if (!wcin || OriginalWord.empty()) {
        wcerr << L"Некорректное слово.\n";
        return 1;
    }

    random_device RandomDevice;
    mt19937 Generator(RandomDevice());
    const size_t AttemptCount = ShuffleUntilOriginal(OriginalWord, Generator);

    wcout << AttemptCount << L" попыток\n";
    return 0;
}
