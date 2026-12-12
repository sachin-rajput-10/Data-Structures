
#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

vector<int> g[2 * N];
int tin[2 * N], low[2 * N], comp[2 * N];
bool vis[2 * N];
stack<int> st;

int timer = 0, cnt = 0;

void tarjan(int u) {
    tin[u] = low[u] = ++timer;
    st.push(u);
    vis[u] = true;

    for (int v : g[u]) {
        if (!tin[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }
        else if (vis[v]) {
            low[u] = min(low[u], tin[v]);
        }
    }

    if (low[u] == tin[u]) {
        while (true) {
            int v = st.top();
            st.pop();

            vis[v] = false;
            comp[v] = cnt;

            if (v == u) break;
        }
        cnt++;
    }
}

// Positive x -> even node, negative x -> odd node
int literal(int x) {
    int v = 2 * (abs(x) - 1);
    return (x < 0) ? (v ^ 1) : v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        a = literal(a);
        b = literal(b);

        g[a ^ 1].push_back(b);
        g[b ^ 1].push_back(a);
    }

    for (int i = 0; i < 2 * n; i++) {
        if (!tin[i]) tarjan(i);
    }

    for (int i = 0; i < 2 * n; i += 2) {
        if (comp[i] == comp[i ^ 1]) {
            cout << "UNSATISFIABLE\n";
            return 0;
        }
    }

    cout << "SATISFIABLE\n";

    return 0;
}
