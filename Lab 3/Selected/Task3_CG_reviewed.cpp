// TO FIX
// - несоответствие имён стандарту.
// - разделить чтение, поиск в ширину и вывод на функции.
// - проверять ограничения на число городов, K и L.
// - проверять корректность матрицы смежности.
// - возвращать код ошибки при некорректном вводе.
// - добавить XML-документацию ко всем функциям.
//
// #include <iostream>
// #include <fstream>
// #include <queue>
// #include <vector>
// 
// using namespace std;
// 
// int main() {
//     string FileName;
//     int K, L;
// 
//     cout << "Введите имя файла: ";
//     cin >> FileName;
// 
//     cout << "Введите номер города K: ";
//     cin >> K;
// 
//     cout << "Введите минимальное число пересадок L: ";
//     cin >> L;
// 
//     ifstream fin(FileName);
// 
//     if (!fin) {
//         cout << "Ошибка открытия файла";
//         return 0;
//     }
// 
//     int n;
//     fin >> n;
// 
//     vector<vector<int>> m(n, vector<int>(n));
// 
//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < n; j++) {
//             fin >> m[i][j];
//         }
//     }
// 
//     K--; // переходим к нумерации с 0
// 
//     vector<int> dist(n, -1); // dist[i] — минимальное число перелётов до города i
//     queue<int> q;
// 
//     dist[K] = 0;
//     q.push(K);
// 
//     while (!q.empty()) {
//         int v = q.front();
//         q.pop();
// 
//         for (int to = 0; to < n; to++) {
//             if (m[v][to] == 1 && dist[to] == -1) {
//                 dist[to] = dist[v] + 1;
//                 q.push(to);
//             }
//         }
//     }
// 
//     bool found = false;
// 
//     for (int i = 0; i < n; i++) {
//         if (i != K && dist[i] != -1) {
//             int transfers = dist[i] - 1;
// 
//             if (transfers >= L) {
//                 cout << i + 1 << " ";
//                 found = true;
//             }
//         }
//     }
// 
//     if (!found) {
//         cout << -1;
//     }
// 
//     return 0;
// }

#include <fstream>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

/// <summary>
/// Считывает матрицу смежности схемы авиасообщения.
/// </summary>
/// <param name="_FileName">Имя файла с количеством городов и матрицей.</param>
/// <returns>Матрица смежности ориентированного графа.</returns>
inline vector<vector<int>> ReadAdjacencyMatrix(const string& _FileName) {
    ifstream Input(_FileName);
    if (!Input) {
        throw runtime_error("Не удалось открыть входной файл.");
    }

    int CityCount;
    Input >> CityCount;
    if (!Input || CityCount <= 0 || CityCount > 15) {
        throw invalid_argument("Некорректное количество городов.");
    }

    vector<vector<int>> Matrix(CityCount, vector<int>(CityCount));
    for (int Row = 0; Row < CityCount; ++Row) {
        for (int Column = 0; Column < CityCount; ++Column) {
            Input >> Matrix[Row][Column];
            if (!Input ||
                (Matrix[Row][Column] != 0 &&
                 Matrix[Row][Column] != 1)) {
                throw invalid_argument("Некорректная матрица смежности.");
            }
        }
    }
    return Matrix;
}

/// <summary>
/// Находит минимальное количество перелётов от начального города.
/// </summary>
/// <param name="_Matrix">Матрица смежности схемы авиасообщения.</param>
/// <param name="_StartCity">Индекс начального города с нуля.</param>
/// <returns>Минимальные расстояния или -1 для недостижимых городов.</returns>
inline vector<int> FindShortestDistances(
    const vector<vector<int>>& _Matrix,
    int _StartCity) {
    const int CityCount = static_cast<int>(_Matrix.size());
    vector<int> Distances(CityCount, -1);
    queue<int> Cities;
    Distances[_StartCity] = 0;
    Cities.push(_StartCity);

    while (!Cities.empty()) {
        const int CurrentCity = Cities.front();
        Cities.pop();

        for (int NextCity = 0; NextCity < CityCount; ++NextCity) {
            if (_Matrix[CurrentCity][NextCity] == 1 &&
                Distances[NextCity] == -1) {
                Distances[NextCity] = Distances[CurrentCity] + 1;
                Cities.push(NextCity);
            }
        }
    }
    return Distances;
}

/// <summary>
/// Выводит города, кратчайший путь до которых содержит не менее L пересадок.
/// </summary>
/// <param name="_Distances">Минимальное число перелётов до каждого города.</param>
/// <param name="_MinimumTransfers">Минимальное число пересадок.</param>
/// <returns>true, если найден хотя бы один подходящий город.</returns>
inline bool PrintMatchingCities(const vector<int>& _Distances, int _MinimumTransfers) {
    bool bFound = false;
    const int MinimumFlights = _MinimumTransfers + 1;

    for (size_t Index = 0; Index < _Distances.size(); ++Index) {
        if (_Distances[Index] >= MinimumFlights) {
            cout << Index + 1 << ' ';
            bFound = true;
        }
    }
    if (!bFound) {
        cout << -1;
    }
    cout << '\n';
    return bFound;
}

int main() {
    string FileName;
    int StartCityNumber;
    int MinimumTransfers;

    cout << "Введите имя файла: ";
    cin >> FileName;
    cout << "Введите номер города K: ";
    cin >> StartCityNumber;
    cout << "Введите минимальное число пересадок L: ";
    cin >> MinimumTransfers;

    try {
        const vector<vector<int>> Matrix = ReadAdjacencyMatrix(FileName);
        if (!cin || StartCityNumber < 1 || StartCityNumber > static_cast<int>(Matrix.size()) || MinimumTransfers < 0) {
            throw invalid_argument("Некорректные параметры K или L.");
        }

        const vector<int> Distances = FindShortestDistances(Matrix, StartCityNumber - 1);
        PrintMatchingCities(Distances, MinimumTransfers);
    } catch (const exception& Error) {
        cerr << "Ошибка: " << Error.what() << '\n';
        return 1;
    }
    return 0;
}
