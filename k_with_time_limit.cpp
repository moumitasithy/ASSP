#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

struct Query {
    int T, u, v, id;
};

int main() {
    int n, m;
    cin >> n >> m;

    static long long dist[505][505];

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            dist[i][j] = (i == j ? 0 : INF);

    for(int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        dist[u][v] = min(dist[u][v], w);
    }

    int t[505];
    for(int i = 0; i < n; i++) cin >> t[i];

    int nodeOrder[505];
    for(int i = 0; i < n; i++) nodeOrder[i] = i;

    sort(nodeOrder, nodeOrder + n, [&](int a, int b) {
        return t[a] < t[b];
    });

    int q;
    cin >> q;
    Query qry[505];

    for(int i = 0; i < q; i++) {
        cin >> qry[i].u >> qry[i].v >> qry[i].T;
        qry[i].id = i;
    }

    sort(qry, qry + q, [](Query a, Query b) {
        return a.T < b.T;
    });

    long long ans[505];
    int idx = 0;

    for(int i = 0; i < q; i++) {
        int T = qry[i].T;

        while(idx < n && t[nodeOrder[idx]] <= T) {
            int k = nodeOrder[idx++];
            for(int i = 0; i < n; i++) {
                if(dist[i][k] == INF) continue;
                for(int j = 0; j < n; j++) {
                    if(dist[k][j] == INF) continue;
                    dist[i][j] = min(dist[i][j],
                                      dist[i][k] + dist[k][j]);
                }
            }
        }

        int u = qry[i].u;
        int v = qry[i].v;

        ans[qry[i].id] = (dist[u][v] == INF ? -1 : dist[u][v]);
    }

    for(int i = 0; i < q; i++)
        cout << ans[i] << "\n";
}
