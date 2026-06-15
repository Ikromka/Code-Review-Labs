// TO FIX
// - исправить кодировку текста и привести имена к стандарту.
// - убрать неиспользуемые заголовки и лишние комментарии.
// - не считать записи с ведущим нулём N-разрядными числами.
// - использовать подходящий числовой тип.
// - проверять ограничения на N и K.
//
// //К - ичные числа.Среди чисел в системе счисления с основанием K(2≤K≤10) определить сколько 
// //имеется чисел из N(1 < N < 20, N + K < 26) разрядов таких, что в их записи содержится более 
// //трех подряд идущих нулей.Для того, чтобы избежать переполнения, ответ представьте в виде 
// //вещественного числа.
// 
// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <cmath>
// #include <iomanip>
// #include <climits>
// 
// using namespace std;
// 
// double Count(int N, int K) {
//     // dp[i][j] — количество чисел длины i, заканчивающихся на j подряд идущих нулей
//     // dp[i][4] — количество чисел, где уже было 4+ подряд идущих нулей
//     vector<vector<long long>> dp(N + 1, vector<long long>(5, 0));
// 
//     dp[1][0] = K - 1;  // Любая цифра кроме нуля
//     dp[1][1] = 1;      // Только ноль
// 
//     for (int i = 2; i <= N; i++) {
//         for (int j = 0; j < 4; j++) {
//             dp[i][0] += dp[i - 1][j] * (K - 1);
//         }
//         dp[i][1] += dp[i - 1][0];
//         dp[i][2] += dp[i - 1][1];
//         dp[i][3] += dp[i - 1][2];
// 
//         dp[i][4] += dp[i - 1][3];
// 
//         dp[i][4] += dp[i - 1][4] * K;
//     }
// 
//     double count = dp[N][4]; cout <<"Количество чисел, содержащих болше 3 нулей подряд: "<< count << endl;
//     return count;
// }
// 
// void HomeDyn16() {
//     int N, K;
// 
//     cout<<"Система счисления: ";cin >> K;
//     cout<<"Количество разрядов: ";cin >> N;
// 
//     double all = pow(K, N);
//     cout<<"Общее количество: "<<all<<endl;
//     double result = Count(N, K) / all;
//     cout  << result << endl;
// }
// 
// 
// int main()
// {
//     setlocale(LC_ALL, "ru");
//     HomeDyn16();
// }

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

inline long double CountNumbersWithFourZeros(int _DigitCount, int _Base) {
    vector<vector<long double>> Counts(
        _DigitCount + 1,
        vector<long double>(5, 0.0L));
    Counts[1][0] = _Base - 1;

    for (int Length = 2; Length <= _DigitCount; ++Length) {
        for (int ZeroCount = 0; ZeroCount < 4; ++ZeroCount) {
            Counts[Length][0] +=
                Counts[Length - 1][ZeroCount] * (_Base - 1);
        }
        Counts[Length][1] = Counts[Length - 1][0];
        Counts[Length][2] = Counts[Length - 1][1];
        Counts[Length][3] = Counts[Length - 1][2];
        Counts[Length][4] =
            Counts[Length - 1][3] + Counts[Length - 1][4] * _Base;
    }
    return Counts[_DigitCount][4];
}

int main() {
    int Base;
    int DigitCount;
    cout << "Введите основание системы счисления: ";
    cin >> Base;
    cout << "Введите количество разрядов: ";
    cin >> DigitCount;

    if (!cin || Base < 2 || Base > 10 ||
        DigitCount <= 1 || DigitCount >= 20 ||
        DigitCount + Base >= 26) {
        cerr << "Некорректные входные данные.\n";
        return 1;
    }

    const long double MatchingCount =
        CountNumbersWithFourZeros(DigitCount, Base);
    const long double TotalCount =
        (Base - 1) * pow(static_cast<long double>(Base), DigitCount - 1);
    const long double Probability = MatchingCount / TotalCount;

    cout << fixed << setprecision(10)
         << "Количество подходящих чисел: " << MatchingCount << '\n'
         << "Доля подходящих чисел: " << Probability << '\n';
    return 0;
}