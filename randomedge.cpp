#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

struct Edge {
    int u, v;
    long long w;
};

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<long long>> dist(n+1, vector<long long>(n+1, INF));
    vector<Edge> edges;

    for (int i = 1; i <= n; i++)
        dist[i][i] = 0;

    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        dist[u][v] = min(dist[u][v], w);
        edges.push_back({u, v, w});
    }

    // Floyd–Warshall
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    int s, t;
    cin >> s >> t;

    long long ans = INF;

    for (auto e : edges) {
        if (dist[s][e.u] != INF && dist[e.v][t] != INF) {
            ans = min(ans, dist[s][e.u] + e.w + dist[e.v][t]);
        }
    }

    if (ans == INF) cout << -1 << endl;
    else cout << ans << endl;
}
