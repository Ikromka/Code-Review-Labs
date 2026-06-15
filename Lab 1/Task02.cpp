// TO FIX
// - привести имена и форматирование к стандарту.
// - разделить чтение, расчёт и восстановление пути.
// - исправить восстановление пути от правого нижнего угла к левому верхнему.
// - проверять файлы, размер доски и полноту входных данных.
//
// //Хромой король.На квадратной доске расставлены монеты, достоинством от 1 до
// //100. Хромой король, находящийся в правом нижнем углу, мечтает попасть в левый верхний.
// //При этом он может передвигаться только в клетку слева или сверху и хочет, чтобы сумма всех
// //монет, оказавшихся у него на пути, была бы максимальной.Определить эту сумму и путь, каким
// //образом должен двигаться король, чтобы ее собрать.Ввод и вывод организовать при помощи
// //текстовых файлов.Формат входных данных : в первой строке входного файла записано число N
// //- размер доски(1 < N < 80).Далее следует N строк, каждая из которых содержит N целых чисел,
// //представляющих доску.В первую строку выходного файл нужно вывести единственное число :
// //максимальную сумму, а во второй строке вывести путь в виде строки символов, обозначив символом L 
// //движение влево, а символом U - движение вверх.
// 
// #include <iostream>
// #include <fstream>
// #include <vector>
// 
// using namespace std;
// 
// int main() {
//     ifstream input("a.txt");
//     ofstream output("b.txt");
// 
//     int N;
//     input >> N;
// 
//     // Используем вектор векторов для представления доски
//     vector<vector<int>> docka(N, vector<int>(N));
// 
//     // Чтение доски из файла
//     for (int i = 0; i < N; ++i) {
//         for (int j = 0; j < N; ++j) {
//             input >> docka[i][j];
//         }
//     }
// 
//     // Вектор для хранения максимальных сумм
//     vector< vector<int>> dp(N, vector<int>(N, 0));
// 
//     // Начальная позиция (правый нижний угол)
//     dp[N - 1][N - 1] = docka[N - 1][N - 1];
// 
//     // Заполнение таблицы максимальных сумм
//     for (int i = N - 1; i >= 0; --i) {
//         for (int j = N - 1; j >= 0; --j) {
//             if (i < N - 1) {
//                 dp[i][j] = max(dp[i][j], dp[i + 1][j] + docka[i][j]);
//             }
//             if (j < N - 1) {
//                 dp[i][j] = max(dp[i][j], dp[i][j + 1] + docka[i][j]);
//             }
//         }
//     }
// 
//     // Максимальная сумма монет
//     int maxSum = dp[0][0];
//     output << maxSum << endl;
// 
//     // Восстановление пути
//     vector<char> path;
//     int x = 0, y = 0;
// 
//     while (x < N - 1 || y < N - 1) {
//         if (x == N - 1) { // можем двигаться только вверх
//             path.push_back('L');
//             y++;
//         }
//         else if (y == N - 1) { // можем двигаться только влево
//             path.push_back('U');
//             x++;
//         }
//         else if (dp[x + 1][y] > dp[x][y + 1]) { // двигаться вверх
//             path.push_back('L');
//             y++;
//         }
//         else { 
//             path.push_back('U'); // двигаться влево
//             x++;
//         }
//     }
// 
//     // Вывод пути
//     for (char move : path) {
//         output << move;
//     }
//     output << endl;
// 
//     input.close();
//     output.close();
// 
//     return 0;
// }

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

inline vector<vector<int>> ReadBoard(ifstream& _Input, int _Size) {
    vector<vector<int>> Board(_Size, vector<int>(_Size));
    for (int Row = 0; Row < _Size; ++Row) {
        for (int Column = 0; Column < _Size; ++Column) {
            _Input >> Board[Row][Column];
        }
    }
    return Board;
}

inline vector<vector<int>> CalculateMaximumSums(
    const vector<vector<int>>& _Board) {
    const int Size = static_cast<int>(_Board.size());
    vector<vector<int>> MaximumSums(Size, vector<int>(Size));
    MaximumSums[Size - 1][Size - 1] = _Board[Size - 1][Size - 1];

    for (int Row = Size - 1; Row >= 0; --Row) {
        for (int Column = Size - 1; Column >= 0; --Column) {
            if (Row == Size - 1 && Column == Size - 1) {
                continue;
            }
            int BestPreviousSum = 0;
            if (Row + 1 < Size) {
                BestPreviousSum = MaximumSums[Row + 1][Column];
            }
            if (Column + 1 < Size) {
                BestPreviousSum =
                    max(BestPreviousSum, MaximumSums[Row][Column + 1]);
            }
            MaximumSums[Row][Column] = BestPreviousSum + _Board[Row][Column];
        }
    }
    return MaximumSums;
}

inline string RestorePath(const vector<vector<int>>& _MaximumSums) {
    int Row = 0;
    int Column = 0;
    const int Size = static_cast<int>(_MaximumSums.size());
    string ReversePath;

    while (Row < Size - 1 || Column < Size - 1) {
        if (Row == Size - 1) {
            ReversePath.push_back('L');
            ++Column;
        } else if (Column == Size - 1) {
            ReversePath.push_back('U');
            ++Row;
        } else if (_MaximumSums[Row + 1][Column] >=
                   _MaximumSums[Row][Column + 1]) {
            ReversePath.push_back('U');
            ++Row;
        } else {
            ReversePath.push_back('L');
            ++Column;
        }
    }

    reverse(ReversePath.begin(), ReversePath.end());
    return ReversePath;
}

int main() {
    ifstream Input("a.txt");
    ofstream Output("b.txt");
    int Size;
    if (!Input || !Output || !(Input >> Size) || Size <= 1 || Size >= 80) {
        cerr << "Некорректный файл или размер доски.\n";
        return 1;
    }

    const vector<vector<int>> Board = ReadBoard(Input, Size);
    if (!Input) {
        cerr << "В файле недостаточно элементов доски.\n";
        return 1;
    }

    const vector<vector<int>> MaximumSums = CalculateMaximumSums(Board);
    Output << MaximumSums[0][0] << '\n'
           << RestorePath(MaximumSums) << '\n';
    return 0;
}
