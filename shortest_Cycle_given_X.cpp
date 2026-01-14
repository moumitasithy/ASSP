//X..i..X
//dist[X][i]+dist[i][X]
//we just need any i!=X ans=min(dist[X][i]+dist[i][x])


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

    int X;
    cin >> X;

    // Full Floyd–Warshall
    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            if(dist[i][k] == INF) continue;
            for(int j = 0; j < n; j++) {
                if(dist[k][j] == INF) continue;
                dist[i][j] = min(dist[i][j],
                                  dist[i][k] + dist[k][j]);
            }
        }
    }

    long long ans = INF;
    for(int i = 0; i < n; i++) {
        if(i == X) continue;
        if(dist[X][i] < INF && dist[i][X] < INF) {
            ans = min(ans, dist[X][i] + dist[i][X]);
        }
    }

    if(ans == INF) cout << -1 << "\n";
    else cout << ans << "\n";
}
