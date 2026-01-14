/*For each pair (i, j):

shortest distance

number of shortest paths*/



/*dist[i][j]  → shortest distance
ways[i][j]  → number of shortest paths
*/



#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<long long>> dist(n, vector<long long>(n, INF));
    vector<vector<long long>> ways(n, vector<long long>(n, 0));

    for(int i = 0; i < n; i++) {
        dist[i][i] = 0;
        ways[i][i] = 1;
    }

    for(int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        if(w < dist[u][v]) {
            dist[u][v] = w;
            ways[u][v] = 1;
        } else if(w == dist[u][v]) {
            ways[u][v]++;
        }
    }

    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            if(dist[i][k] == INF) continue;
            for(int j = 0; j < n; j++) {
                if(dist[k][j] == INF) continue;

                long long nd = dist[i][k] + dist[k][j];

                if(nd < dist[i][j]) {
                    dist[i][j] = nd;
                    ways[i][j] = ways[i][k] * ways[k][j];
                }
                else if(nd == dist[i][j]) {
                    ways[i][j] += ways[i][k] * ways[k][j];
                }
            }
        }
    }

    // example output: full table
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(dist[i][j] == INF)
                cout << "-1 0  ";
            else
                cout << dist[i][j] << " " << ways[i][j] << "  ";
        }
        cout << "\n";
    }
}
