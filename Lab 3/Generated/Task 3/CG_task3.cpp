#include <iostream>
#include <fstream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    string FileName;
    int K, L;

    cout << "Введите имя файла: ";
    cin >> FileName;

    cout << "Введите номер города K: ";
    cin >> K;

    cout << "Введите минимальное число пересадок L: ";
    cin >> L;

    ifstream fin(FileName);

    if (!fin) {
        cout << "Ошибка открытия файла";
        return 0;
    }

    int n;
    fin >> n;

    vector<vector<int>> m(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fin >> m[i][j];
        }
    }

    K--; // переходим к нумерации с 0

    vector<int> dist(n, -1); // dist[i] — минимальное число перелётов до города i
    queue<int> q;

    dist[K] = 0;
    q.push(K);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int to = 0; to < n; to++) {
            if (m[v][to] == 1 && dist[to] == -1) {
                dist[to] = dist[v] + 1;
                q.push(to);
            }
        }
    }

    bool found = false;

    for (int i = 0; i < n; i++) {
        if (i != K && dist[i] != -1) {
            int transfers = dist[i] - 1;

            if (transfers >= L) {
                cout << i + 1 << " ";
                found = true;
            }
        }
    }

    if (!found) {
        cout << -1;
    }

    return 0;
}

// Самый короткий