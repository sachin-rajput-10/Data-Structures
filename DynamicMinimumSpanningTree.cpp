
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 400005;

struct Node {
    int ch[2]{};
    int p = 0;
    bool rev = false;

    ll val = LLONG_MIN;
    ll mx = LLONG_MIN;
    int mxid = 0;
};

Node t[MAXN];
int stk[MAXN];

bool isRoot(int x) {
    int p = t[x].p;
    return !p || (t[p].ch[0] != x && t[p].ch[1] != x);
}

void pushRev(int x) {
    if (!x) return;

    swap(t[x].ch[0], t[x].ch[1]);
    t[x].rev ^= 1;
}

void pushDown(int x) {
    if (t[x].rev) {
        pushRev(t[x].ch[0]);
        pushRev(t[x].ch[1]);
        t[x].rev = false;
    }
}

void pull(int x) {
    t[x].mx = t[x].val;
    t[x].mxid = x;

    for (int d = 0; d < 2; d++) {
        int c = t[x].ch[d];

        if (c && t[c].mx > t[x].mx) {
            t[x].mx = t[c].mx;
            t[x].mxid = t[c].mxid;
        }
    }
}

void rotate(int x) {
    int y = t[x].p;
    int z = t[y].p;

    int d = (t[y].ch[1] == x);
    int b = t[x].ch[d ^ 1];

    if (!isRoot(y))
        t[z].ch[t[z].ch[1] == y] = x;

    t[x].p = z;
    t[x].ch[d ^ 1] = y;
    t[y].p = x;
    t[y].ch[d] = b;

    if (b) t[b].p = y;

    pull(y);
    pull(x);
}

void splay(int x) {
    int y = x, top = 0;
    stk[++top] = y;

    while (!isRoot(y)) {
        y = t[y].p;
        stk[++top] = y;
    }

    while (top)
        pushDown(stk[top--]);

    while (!isRoot(x)) {
        int y = t[x].p;
        int z = t[y].p;

        if (!isRoot(y)) {
            bool a = (t[y].ch[0] == x);
            bool b = (t[z].ch[0] == y);

            rotate(a == b ? y : x);
        }

        rotate(x);
    }
}

void access(int x) {
    int last = 0;

    for (int y = x; y; y = t[y].p) {
        splay(y);

        t[y].ch[1] = last;

        if (last)
            t[last].p = y;

        pull(y);
        last = y;
    }

    splay(x);
}

void makeroot(int x) {
    access(x);
    pushRev(x);
}

int findroot(int x) {
    access(x);

    while (true) {
        pushDown(x);

        if (!t[x].ch[0])
            break;

        x = t[x].ch[0];
    }

    splay(x);
    return x;
}

bool connected(int x, int y) {
    return findroot(x) == findroot(y);
}

void link(int x, int y) {
    makeroot(x);

    if (findroot(y) != x)
        t[x].p = y;
}

void cut(int x, int y) {
    makeroot(x);
    access(y);

    if (t[y].ch[0] == x && !t[x].ch[1]) {
        t[y].ch[0] = 0;
        t[x].p = 0;
        pull(y);
    }
}

int pathMax(int x, int y) {
    makeroot(x);
    access(y);

    return t[y].mxid;
}

struct Edge {
    int u = 0, v = 0;
    ll w = 0;
    bool active = false;
    bool tree = false;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<Edge> edges(q + 1);

    ll total = 0;

    for (int i = 1; i <= q; i++) {
        int type;
        cin >> type;

        // INSERT EDGE
        if (type == 1) {
            int u, v;
            ll w;

            cin >> u >> v >> w;

            edges[i] = {u, v, w, true, false};

            int id = n + i;

            t[id].val = w;
            pull(id);

            if (u == v)
                continue;

            if (!connected(u, v)) {
                link(u, id);
                link(id, v);

                edges[i].tree = true;
                total += w;
            }
            else {
                int old = pathMax(u, v);
                int oldId = old - n;

                if (t[old].val > w) {
                    cut(edges[oldId].u, old);
                    cut(old, edges[oldId].v);

                    edges[oldId].tree = false;
                    total -= edges[oldId].w;

                    link(u, id);
                    link(id, v);

                    edges[i].tree = true;
                    total += w;
                }
            }
        }

        // DELETE EDGE
        else if (type == 2) {
            int id;
            cin >> id;

            if (id < 1 || id > q || !edges[id].active)
                continue;

            edges[id].active = false;

            if (!edges[id].tree)
                continue;

            int edgeNode = n + id;

            cut(edges[id].u, edgeNode);
            cut(edgeNode, edges[id].v);

            edges[id].tree = false;
            total -= edges[id].w;

            // Find minimum replacement edge
            int best = -1;

            for (int j = 1; j <= q; j++) {
                if (!edges[j].active || edges[j].tree)
                    continue;

                int a = edges[j].u;
                int b = edges[j].v;

                if (a == b || connected(a, b))
                    continue;

                if (best == -1 || edges[j].w < edges[best].w)
                    best = j;
            }

            if (best != -1) {
                int newNode = n + best;

                link(edges[best].u, newNode);
                link(newNode, edges[best].v);

                edges[best].tree = true;
                total += edges[best].w;
            }
        }

        // PRINT MST WEIGHT
        else if (type == 3) {
            cout << total << '\n';
        }
    }

    return 0;
}
