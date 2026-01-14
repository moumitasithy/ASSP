vector<int> eccentricity(n, 0);

// compute eccentricity
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        eccentricity[i] = max(eccentricity[i], dist[i][j]);
    }
}

// compute radius
int radius = INT_MAX;
for (int i = 0; i < n; i++) {
    radius = min(radius, eccentricity[i]);
}

// find central cities
vector<int> centers;
for (int i = 0; i < n; i++) {
    if (eccentricity[i] == radius)
        centers.push_back(i);
}
//floyd warshell por add