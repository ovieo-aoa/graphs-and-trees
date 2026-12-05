#include <bits/stdc++.h>

using namespace std;

int N;
vector<vector<int>> adj;
vector<bool> visited;

int dfs(int u) {
    visited[u] = true;
    int count = 1;
    for (int v : adj[u]) {
        if (!visited[v]) {
            count += dfs(v);
        }
    }
    return count;
}

int main() {
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    cin >> N;
    vector<long long> x(N), y(N), p(N);
    for (int i = 0; i < N; i++) {
        cin >> x[i] >> y[i] >> p[i];
    }

    adj.resize(N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];
            if (dx * dx + dy * dy <= p[i] * p[i]) {
                adj[i].push_back(j);
            }
        }
    }

    int max_cows = 0;
    for (int i = 0; i < N; i++) {
        visited.assign(N, false);
        max_cows = max(max_cows, dfs(i));
    }

    cout << max_cows << "\n";
    return 0;
}
