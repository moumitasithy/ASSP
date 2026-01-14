#include <bits/stdc++.h>
using namespace std;

static const long long INF = 4e18;

int n, m;
vector<vector<long long>> dist;
vector<int> deg;
long long totalWeight = 0;

/*
  Recursive function:
  odd = list of odd degree vertices (remaining)
  returns minimum cost to pair them
*/
long long solveOdd(vector<int> odd) {
    // Base case: no odd vertex left
    if (odd.empty())
        return 0;

    long long ans = INF;

    // Take first odd vertex
    int u = odd[0];

    // Try pairing u with every other odd vertex
    for (int i = 1; i < (int)odd.size(); i++) {
        int v = odd[i];

        // Make new list after removing u and v
        vector<int> nextOdd;
        for (int j = 1; j < (int)odd.size(); j++) {
            if (j != i)
                nextOdd.push_back(odd[j]);
        }

        long long cost = dist[u][v] + solveOdd(nextOdd);
        ans = min(ans, cost);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    dist.assign(n + 1, vector<long long>(n + 1, INF));
    deg.assign(n + 1, 0);

    for (int i = 1; i <= n; i++)
        dist[i][i] = 0;

    // Read edges
    for (int i = 0; i < m; i++) {
        int x, y;
        long long w;
        cin >> x >> y >> w;

        totalWeight += w;

        if (x == y) {
            // self-loop adds degree 2
            deg[x] += 2;
            dist[x][x] = min(dist[x][x], w);
        } else {
            deg[x]++;
            deg[y]++;
            dist[x][y] = min(dist[x][y], w);
            dist[y][x] = min(dist[y][x], w);
        }
    }

    // No edges → no cycle
    if (m == 0) {
        cout << -1 << "\n";
        return 0;
    }

    // Floyd–Warshall (all-pairs shortest path)
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    // Check connectivity from vertex 1
    for (int i = 1; i <= n; i++) {
        if (deg[i] > 0 && dist[1][i] == INF) {
            cout << -1 << "\n";
            return 0;
        }
    }

    // Collect odd degree vertices
    vector<int> odd;
    for (int i = 1; i <= n; i++) {
        if (deg[i] % 2 == 1)
            odd.push_back(i);
    }

    // If already Eulerian
    if (odd.empty()) {
        cout << totalWeight << "\n";
        return 0;
    }

    // Extra cost to pair odd vertices
    long long extra = solveOdd(odd);

    if (extra >= INF)
        cout << -1 << "\n";
    else
        cout << totalWeight + extra << "\n";

    return 0;
}


/*তোমাকে দেওয়া হয়েছে একটি undirected weighted graph।

তোমাকে বের করতে হবে—

vertex 1 থেকে শুরু করে এমন সবচেয়ে ছোট একটি cycle,
যেটা গ্রাফের সব edge অন্তত একবার করে ব্যবহার করবে।

🔁 আবার vertex 1-এই ফিরে আসতে হবে।*/
//।

/*🔹 গুরুত্বপূর্ণ শর্তগুলো

গ্রাফে:

multiple edges থাকতে পারে (একই দুই vertex-এর মাঝে একাধিক edge)

self-loop থাকতে পারে (যেমন 2 → 2)

সব edge কমপক্ষে একবার ব্যবহার করতে হবে

যদি এমন cycle না থাকে, তাহলে -1 প্রিন্ট করতে হবে*/




/*আসা

🔹 কখন solution সম্ভব?

একটা undirected graph-এ Eulerian cycle থাকবে যদি:

1️⃣ যেসব vertex-এর degree > 0
👉 তারা সবাই vertex 1 থেকে reachable হয়

2️⃣ সব vertex-এর degree even হয়

🔹 যদি সব vertex-এর degree even হয়?

✔️ তাহলে সরাসরি Eulerian cycle সম্ভব
✔️ উত্তর = সব edge-এর weight এর যোগফল*/

//odd vertex er jonno floyed warshell lage