#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    string FileName;
    int K, L;
    
    // Ввод имени файла и параметров
    cin >> FileName >> K >> L;
    K--; // Переводим в 0-индексацию
    
    ifstream file(FileName);
    if (!file.is_open()) {
        cout << -1 << endl;
        return 0;
    }
    
    int n;
    file >> n;
    
    vector<vector<int>> matrix(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            file >> matrix[i][j];
        }
    }
    file.close();
    
    // BFS для нахождения кратчайших расстояний от города K
    vector<int> dist(n, INT_MAX);
    queue<int> q;
    
    dist[K] = 0;
    q.push(K);
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        for (int neighbor = 0; neighbor < n; neighbor++) {
            if (matrix[current][neighbor] == 1 && dist[neighbor] == INT_MAX) {
                dist[neighbor] = dist[current] + 1;
                q.push(neighbor);
            }
        }
    }
    
    // Ищем города, для которых кратчайшее расстояние равно L+1
    vector<int> result;
    int target_dist = L + 1;
    
    for (int city = 0; city < n; city++) {
        if (dist[city] == target_dist) {
            result.push_back(city + 1); // Возвращаем 1-индексацию
        }
    }
    
    // Вывод результата
    if (result.empty()) {
        cout << -1 << endl;
    } else {
        sort(result.begin(), result.end());
        for (size_t i = 0; i < result.size(); i++) {
            cout << result[i];
            if (i != result.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
    
    return 0;
}

// Ищет =L+1 вместо >=L