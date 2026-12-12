
#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

long long a[N], sum[4 * N], mx[4 * N], smx[4 * N];
int cnt[4 * N];

void build(int p, int l, int r) {
    if (l == r) {
        sum[p] = mx[p] = a[l];
        smx[p] = LLONG_MIN;
        cnt[p] = 1;
        return;
    }

    int m = (l + r) / 2;

    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);

    sum[p] = sum[p * 2] + sum[p * 2 + 1];
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);

    smx[p] = max(
        mx[p * 2] == mx[p] ? smx[p * 2] : mx[p * 2],
        mx[p * 2 + 1] == mx[p] ? smx[p * 2 + 1] : mx[p * 2 + 1]
    );

    cnt[p] = (mx[p * 2] == mx[p] ? cnt[p * 2] : 0)
           + (mx[p * 2 + 1] == mx[p] ? cnt[p * 2 + 1] : 0);
}

void apply(int p, long long x) {
    if (mx[p] <= x)
        return;

    sum[p] -= (mx[p] - x) * cnt[p];
    mx[p] = x;
}

void push(int p) {
    apply(p * 2, mx[p]);
    apply(p * 2 + 1, mx[p]);
}

void chmin(int p, int l, int r, int ql, int qr, long long x) {
    if (r < ql || l > qr || mx[p] <= x)
        return;

    if (ql <= l && r <= qr && smx[p] < x) {
        apply(p, x);
        return;
    }

    push(p);

    int m = (l + r) / 2;

    chmin(p * 2, l, m, ql, qr, x);
    chmin(p * 2 + 1, m + 1, r, ql, qr, x);

    sum[p] = sum[p * 2] + sum[p * 2 + 1];
    mx[p] = max(mx[p * 2], mx[p * 2 + 1]);

    smx[p] = max(
        mx[p * 2] == mx[p] ? smx[p * 2] : mx[p * 2],
        mx[p * 2 + 1] == mx[p] ? smx[p * 2 + 1] : mx[p * 2 + 1]
    );

    cnt[p] = (mx[p * 2] == mx[p] ? cnt[p * 2] : 0)
           + (mx[p * 2 + 1] == mx[p] ? cnt[p * 2 + 1] : 0);
}

long long query(int p, int l, int r, int ql, int qr) {
    if (r < ql || l > qr)
        return 0;

    if (ql <= l && r <= qr)
        return sum[p];

    push(p);

    int m = (l + r) / 2;

    return query(p * 2, l, m, ql, qr)
         + query(p * 2 + 1, m + 1, r, ql, qr);
}

int main() {
    int n = 6;

    long long v[] = {0, 10, 8, 15, 6, 12, 9};

    for (int i = 1; i <= n; i++)
        a[i] = v[i];

    build(1, 1, n);

    chmin(1, 1, n, 2, 5, 9);

    cout << "Range Sum " << query(1, 1, n, 1, 6);

    return 0;
}
