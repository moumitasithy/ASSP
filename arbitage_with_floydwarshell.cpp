#include <bits/stdc++.h>
using namespace std;

const double INF = 1e18;

int main() {
   

    int n;
    cin >> n;

    // Currency name to index
    unordered_map<string, int> mp;
    for (int i = 0; i < n; i++) {
        string name;
        cin >> name;
        mp[name] = i;
    }

    // Initialize distance matrix
    vector<vector<double>> dist(n, vector<double>(n, INF));
    for (int i = 0; i < n; i++)
        dist[i][i] = 0.0;

    int m;
    cin >> m;

    for (int i = 0; i < m; i++) {
        string from, to;
        double rate;
        cin >> from >> rate >> to;

        int u = mp[from];
        int v = mp[to];

        // weight = -log(rate)
        dist[u][v] = min(dist[u][v], -log(rate));
    }

    // Floyd–Warshall
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // Check for negative cycle
    for (int i = 0; i < n; i++) {
        if (dist[i][i] < 0) {
            cout << "Yes\n";
            return 0;
        }
    }

    cout << "No\n";
    return 0;
}
