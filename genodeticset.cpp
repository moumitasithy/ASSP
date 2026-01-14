#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    int n;
    cin >> n;

    vector<vector<int>> adj(n+1);
    cin.ignore();

    for(int i = 1; i <= n; i++) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        int v;
        while(ss >> v) {
            adj[i].push_back(v);
        }
    }

    // --- Floyd-Warshall initialization ---
    vector<vector<int>> dist(n+1, vector<int>(n+1, INF));
    vector<vector<int>> next(n+1, vector<int>(n+1, -1));

    for(int u = 1; u <= n; u++) {
        dist[u][u] = 0;
        next[u][u] = u;
        for(int v : adj[u]) {
            dist[u][v] = 1;   // unweighted graph
            next[u][v] = v;
        }
    }

    // --- Floyd-Warshall all-pairs shortest paths ---
    for(int k = 1; k <= n; k++) {
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= n; j++) {
                if(dist[i][k] < INF && dist[k][j] < INF) {
                    if(dist[i][j] > dist[i][k] + dist[k][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k]; // path reconstruction
                    }
                }
            }
        }
    }

    int t;
    cin >> t;
    while(t--) {
        vector<int> D;
        string line;
        cin.ignore();
        getline(cin, line);
        stringstream ss(line);
        int x;
        while(ss >> x) D.push_back(x);

        vector<bool> covered(n+1, false);

        cout << "Paths:\n";

        for(int i = 0; i < (int)D.size(); i++) {
            for(int j = i+1; j < (int)D.size(); j++) {
                int u = D[i], v = D[j];

                if(dist[u][v] == INF) continue; // no path

                // Reconstruct path from u to v
                vector<int> path;
                int cur = u;
                while(cur != v) {
                    path.push_back(cur);
                    cur = next[cur][v];
                    if(cur == -1) break; // safety check
                }
                if(cur != -1) path.push_back(v);

                for(int node : path) covered[node] = true;

                cout << u << " -> " << v << " : ";
                for(int node : path) cout << node << " ";
                cout << "(nodes = " << path.size() << ")\n";
            }
        }

        bool ok = true;
        for(int i = 1; i <= n; i++) {
            if(!covered[i]) {
                ok = false;
                break;
            }
        }

        if(ok) cout << "Geodetic set: YES\n";
        else   cout << "Geodetic set: NO\n";

        cout << "-----------------\n";
    }

    return 0; //d{1,2} 1 2 er majhe shortest  distance path e amr all vertex thkte hbe
}