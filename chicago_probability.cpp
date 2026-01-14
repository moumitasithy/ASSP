#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m;
        cin >> n;
        if (n == 0) break;
        cin >> m;

        vector<vector<pair<int, double>>> graph(n + 1);

        for (int i = 0; i < m; i++) {
            int a, b, p;
            cin >> a >> b >> p;
            double prob = p / 100.0;
            graph[a].push_back({b, prob});
            graph[b].push_back({a, prob});
        }

        vector<double> best(n + 1, 0.0);
        priority_queue<pair<double, int>> pq;

        best[1] = 1.0;
        pq.push({1.0, 1});

        while (!pq.empty()) {
            auto [currProb, u] = pq.top();
            pq.pop();

            if (currProb < best[u]) continue;

            for (auto [v, edgeProb] : graph[u]) {
                double newProb = currProb * edgeProb;
                if (newProb > best[v]) {
                    best[v] = newProb;
                    pq.push({newProb, v});
                }
            }
        }

        cout << fixed << setprecision(6)
             << best[n] * 100 << " percent\n";
    }

    return 0;
}
