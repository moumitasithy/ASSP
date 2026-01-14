#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (true) {
        vector<int> degree(26, 0);
        vector<vector<int>> dist(26, vector<int>(26, INF));

        for (int i = 0; i < 26; i++)
            dist[i][i] = 0;

        int totalCost = 0;
        bool hasInput = false;

        while (cin >> s) {
            if (s == "deadend") break;

            hasInput = true;
            int u = s.front() - 'a';
            int v = s.back() - 'a';
            int w = s.length();

            totalCost += w;
            degree[u]++;
            degree[v]++;

            dist[u][v] = min(dist[u][v], w);
            dist[v][u] = min(dist[v][u], w);
        }

        if (!hasInput) break;

        /* Floyd–Warshall */
        for (int k = 0; k < 26; k++)
            for (int i = 0; i < 26; i++)
                for (int j = 0; j < 26; j++)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

        vector<int> odd;
        for (int i = 0; i < 26; i++) {
            if (degree[i] % 2 == 1)
                odd.push_back(i);
        }

        /* If exactly two odd degree nodes */
        if (odd.size() == 2) {
            totalCost += dist[odd[0]][odd[1]];//edge ad kortese odd 2 vertex mane tader majhe amr kono shorashori edgenei tai assp diye je distance ashe yta edge banalm
        }

        cout << totalCost << "\n";
    }

    return 0;
}
