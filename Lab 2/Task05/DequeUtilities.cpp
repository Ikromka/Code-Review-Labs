#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>
#include <random>
#include <stdexcept>

#include "DequeUtilities.h"

using namespace std;

bool IsValidCount(size_t _Count) {
    return _Count >= 5 && _Count % 2 == 1;
}

int ReadValidCount() {
    int Count;
    cout << "Введите нечётное количество элементов, не меньше пяти: ";
    cin >> Count;
    if (!cin || Count < 0 ||
        !IsValidCount(static_cast<size_t>(Count))) {
        throw invalid_argument("Некорректное количество элементов.");
    }
    return Count;
}

deque<int> ReadFromKeyboard() {
    const int Count = ReadValidCount();
    deque<int> Values;
    cout << "Введите элементы: ";
    for (int Index = 0; Index < Count; ++Index) {
        int Value;
        cin >> Value;
        if (!cin) {
            throw invalid_argument("Некорректный элемент.");
        }
        Values.push_back(Value);
    }
    return Values;
}

deque<int> GenerateRandomValues() {
    const int Count = ReadValidCount();
    const unsigned int Seed = static_cast<unsigned int>(
        chrono::steady_clock::now().time_since_epoch().count());
    mt19937 Generator(Seed);
    uniform_int_distribution<int> Distribution(0, 99);
    deque<int> Values;
    for (int Index = 0; Index < Count; ++Index) {
        Values.push_back(Distribution(Generator));
    }
    return Values;
}

deque<int> ReadFromFile() {
    ifstream Input("a.txt");
    if (!Input) {
        throw runtime_error("Не удалось открыть файл a.txt.");
    }
    const deque<int> Values{
        istream_iterator<int>(Input),
        istream_iterator<int>()};
    if (!Input.eof() || !IsValidCount(Values.size())) {
        throw invalid_argument("Файл содержит некорректные данные.");
    }
    return Values;
}

void AddFiveMiddleElements(deque<int>& _Values) {
    const ptrdiff_t MiddleIndex =
        static_cast<ptrdiff_t>(_Values.size() / 2);
    deque<int>::iterator FirstMiddle =
        _Values.begin() + MiddleIndex - 2;
    deque<int>::iterator AfterLastMiddle =
        _Values.begin() + MiddleIndex + 3;
    const deque<int> MiddleValues(FirstMiddle, AfterLastMiddle);
    _Values.insert(
        _Values.begin(),
        MiddleValues.begin(),
        MiddleValues.end());
}

void PrintValues(const deque<int>& _Values) {
    for (deque<int>::const_iterator Iterator = _Values.begin();
         Iterator != _Values.end();
         ++Iterator) {
        cout << *Iterator << ' ';
    }
    cout << '\n';
}
