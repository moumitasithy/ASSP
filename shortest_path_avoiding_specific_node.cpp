//Find shortest path from u to v without passing through node K
//(u বা v নিজে K হলে path invalid)

/*Initialize dist

Floyd–Warshall চালাও

k == K হলে skip

Query answer = dist[u][v]*/


#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<long long>> dist(n, vector<long long>(n, INF));

    for(int i = 0; i < n; i++)
        dist[i][i] = 0;

    for(int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        dist[u][v] = min(dist[u][v], w);
    }

    int K;
    cin >> K;

    for(int k = 0; k < n; k++) {
        if(k == K) continue;   // ❗ avoid K
        for(int i = 0; i < n; i++) {
            if(dist[i][k] == INF) continue;
            for(int j = 0; j < n; j++) {
                if(dist[k][j] == INF) continue;
                dist[i][j] = min(dist[i][j],
                                  dist[i][k] + dist[k][j]);
            }
        }
    }

    int q;
    cin >> q;
    while(q--) {
        int u, v;
        cin >> u >> v;

        if(u == K || v == K || dist[u][v] == INF)
            cout << -1 << "\n";
        else
            cout << dist[u][v] << "\n";
    }
}
