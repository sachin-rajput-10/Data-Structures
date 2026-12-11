
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    long long sum, pref, suff, best;
};

Node t[400005];
int a[100005];

Node merge(Node x, Node y) {
    return {
        x.sum + y.sum,
        max(x.pref, x.sum + y.pref),
        max(y.suff, y.sum + x.suff),
        max(x.best, max(y.best, x.suff + y.pref))
    };
}

void build(int v, int l, int r) {
    if (l == r) {
        t[v] = {a[l], a[l], a[l], a[l]};
        return;
    }

    int m = (l + r) / 2;

    build(v * 2, l, m);
    build(v * 2 + 1, m + 1, r);

    t[v] = merge(t[v * 2], t[v * 2 + 1]);
}

Node query(int v, int l, int r, int ql, int qr) {
    if (l == ql && r == qr)
        return t[v];

    int m = (l + r) / 2;

    if (qr <= m)
        return query(v * 2, l, m, ql, qr);

    if (ql > m)
        return query(v * 2 + 1, m + 1, r, ql, qr);

    return merge(
        query(v * 2, l, m, ql, m),
        query(v * 2 + 1, m + 1, r, m + 1, qr)
    );
}

int main() {
    int n = 8;

    int arr[] = {-2, 1, -3, 4, -1, 2, 1, -5};

    for (int i = 0; i < n; i++)
        a[i] = arr[i];

    build(1, 0, n - 1);

    cout << query(1, 0, n - 1, 0, 7).best << endl;

    return 0;
}
