#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<long long>> dist(n, vector<long long>(n, INF));

    for(int i = 0; i < n; i++)
        dist[i][i] = 0;

    for(int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        dist[a][b] = min(dist[a][b], c); // multiple edges handle
    }

    int Y, Z;
    cin >> Y >> Z;

    // Floyd–Warshall
    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            if(dist[i][k] == INF) continue;
            for(int j = 0; j < n; j++) {
                if(dist[k][j] == INF) continue;
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    int q;
    cin >> q;

    while(q--) {
        int a, b;
        cin >> a >> b;

        long long ans = INF;

        if(dist[a][Y] < INF && dist[Y][b] < INF)
            ans = min(ans, dist[a][Y] + dist[Y][b]);

        if(dist[a][Z] < INF && dist[Z][b] < INF)
            ans = min(ans, dist[a][Z] + dist[Z][b]);

        if(ans == INF) cout << -1 << "\n";
        else cout << ans << "\n";
    }

    return 0;
}
