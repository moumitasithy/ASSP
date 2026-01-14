#include <bits/stdc++.h>
using namespace std;

const double INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        vector<double> x(N), y(N);
        for (int i = 0; i < N; i++) {
            cin >> x[i] >> y[i];
        }

        vector<vector<double>> dist(N, vector<double>(N, INF));
        vector<vector<bool>> hasEdge(N, vector<bool>(N, false));

        for (int i = 0; i < N; i++)
            dist[i][i] = 0.0;

        for (int i = 0; i < M; i++) {
            int u, v;
            cin >> u >> v;
            u--; v--;
            double d = hypot(x[u] - x[v], y[u] - y[v]);
            dist[u][v] = dist[v][u] = d;
            hasEdge[u][v] = hasEdge[v][u] = true;
        }

        /* PreCost: APSP before adding any road */
        vector<vector<double>> pre = dist;
        for (int k = 0; k < N; k++)
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    pre[i][j] = min(pre[i][j], pre[i][k] + pre[k][j]);

        double bestGain = 0.0;
        int bestU = -1, bestV = -1;
        double bestLen = INF;

        /* Try adding every missing edge */
        for (int u = 0; u < N; u++) {
            for (int v = u + 1; v < N; v++) {
                if (hasEdge[u][v]) continue;

                double len = hypot(x[u] - x[v], y[u] - y[v]);

                vector<vector<double>> cur = pre;
                cur[u][v] = cur[v][u] = len;

                /* Floyd-Warshall with new edge */
                for (int k = 0; k < N; k++)
                    for (int i = 0; i < N; i++)
                        for (int j = 0; j < N; j++)
                            cur[i][j] = min(cur[i][j], cur[i][k] + cur[k][j]);

                double gain = 0.0;
                for (int i = 0; i < N; i++)
                    for (int j = 0; j < N; j++)
                        gain += (pre[i][j] - cur[i][j]);

                bool take = false;

if (gain > bestGain) {
    take = true;
}
else if (fabs(gain - bestGain) < 1e-9) {//equal bujhai

    if (len < bestLen) {
        take = true;
    }
    else if (fabs(len - bestLen) < 1e-9) {

        if (u < bestU || (u == bestU && v < bestV)) {
            take = true;
        }
    }
}

if (take) {
    bestGain = gain;
    bestLen = len;
    bestU = u;
    bestV = v;
}

            }
        }

        if (bestGain <= 1.0) {
            cout << "No road required\n";
        } else {
            cout << bestU + 1 << " " << bestV + 1 << "\n";
        }
    }

    return 0;
}

//edge na thkle edge add korte hbe
