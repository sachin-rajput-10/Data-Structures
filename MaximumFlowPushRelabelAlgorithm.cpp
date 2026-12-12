
#include <bits/stdc++.h>
using namespace std;

struct PushRelabel {
    struct Edge {
        int to, rev, cap;
    };

    int n;
    vector<vector<Edge>> g;
    vector<int> h, excess, ptr;

    PushRelabel(int n)
        : n(n), g(n), h(n), excess(n), ptr(n) {}

    void addEdge(int u, int v, int c) {
        Edge a = {v, (int)g[v].size(), c};
        Edge b = {u, (int)g[u].size(), 0};

        g[u].push_back(a);
        g[v].push_back(b);
    }

    void push(int u, Edge &e) {
        int d = min(excess[u], e.cap);

        if (d <= 0 || h[u] != h[e.to] + 1)
            return;

        e.cap -= d;
        g[e.to][e.rev].cap += d;

        excess[u] -= d;
        excess[e.to] += d;
    }

    void relabel(int u) {
        int best = INT_MAX;

        for (auto &e : g[u]) {
            if (e.cap > 0)
                best = min(best, h[e.to]);
        }

        if (best != INT_MAX)
            h[u] = best + 1;
    }

    int maxflow(int s, int t) {
        h[s] = n;

        for (auto &e : g[s]) {
            int d = e.cap;
            e.cap = 0;

            g[e.to][e.rev].cap += d;
            excess[e.to] += d;
            excess[s] -= d;
        }

        while (true) {
            bool changed = false;

            for (int u = 0; u < n; u++) {
                if (u == s || u == t || excess[u] <= 0)
                    continue;

                while (excess[u] > 0) {
                    if (ptr[u] == (int)g[u].size()) {
                        relabel(u);
                        ptr[u] = 0;
                        changed = true;

                        if (h[u] >= 2 * n)
                            break;
                    }
                    else {
                        int before = excess[u];

                        push(u, g[u][ptr[u]]);

                        if (before == excess[u])
                            ptr[u]++;
                        else
                            changed = true;
                    }
                }
            }

            if (!changed)
                break;
        }

        return excess[t];
    }
};

int main() {
    PushRelabel mf(4);

    mf.addEdge(0, 1, 3);
    mf.addEdge(0, 2, 2);
    mf.addEdge(0, 2, 1);
    mf.addEdge(0, 3, 2);
    mf.addEdge(2, 3, 4);

    cout << "Maximum Flow: " << mf.maxflow(0, 3) << '\n';

    return 0;
}
