#include <bits/stdc++.h>
using namespace std;

static const long long INF = 1e18;

int main() {
    
    int n, m, q;
    cin >> n >> m >> q;

    // Distance matrix
    vector<vector<long long>> dist(n + 1, vector<long long>(n + 1, INF));

    // Distance from node to itself is 0
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
    }

    // Read roads
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        // Take minimum in case of multiple edges
        dist[a][b] = min(dist[a][b], c);
        
    }

    // Floyd–Warshall
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            if (dist[i][k] == INF) continue;
            for (int j = 1; j <= n; j++) {
                if (dist[k][j] == INF) continue;
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
double sum=0;
    // Answer queries
   for( int i=1;i<=n;i++){
    for(int j=1;i<=n;j++){
        sum+=dist[i][j];
    }
   }
   cout<<sum/n*(n-1);

    return 0;
}
