#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    // Входные данные для поиска
    string fileName = "input.txt"; // Имя файла со схемой
    int K, L;
    
    cout << "Введите номер стартового города K: ";
    cin >> K;
    cout << "Введите минимальное количество пересадок L: ";
    cin >> L;

    ifstream file(fileName);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла!" << endl;
        return 1;
    }

    int n;
    file >> n;

    // Считывание матрицы смежности (переводим в 0-индексацию)
    vector<vector<int>> adj(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            file >> adj[i][j];
        }
    }
    file.close();

    // Корректируем индекс стартового города (из 1-индексации в 0-индексацию)
    int startCity = K - 1;

    // Вектор расстояний, изначально заполненный -1
    vector<int> dist(n, -1);
    queue<int> q;

    // Инициализация BFS
    dist[startCity] = 0;
    q.push(startCity);

    // Алгоритм BFS для поиска кратчайших путей
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 0; v < n; ++v) {
            if (adj[u][v] == 1 && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    // Целевое количество ребер (перелеты = пересадки + 1)
    int targetDist = L + 1;
    vector<int> result;

    // Сбор подходящих городов
    for (int i = 0; i < n; ++i) {
        if (dist[i] == targetDist) {
            result.push_back(i + 1); // Возвращаем к 1-индексации
        }
    }

    // Вывод результатов
    if (result.empty()) {
        cout << -1 << endl;
    } else {
        // Сортировка по возрастанию
        sort(result.begin(), result.end());
        for (size_t i = 0; i < result.size(); ++i) {
            cout << result[i] << (i + 1 == result.size() ? "" : " ");
        }
        cout << endl;
    }

    return 0;
}
