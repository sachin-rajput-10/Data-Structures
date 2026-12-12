
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Overflow-safe modular multiplication
ll mul(ll a, ll b, ll mod) {
    ll result = 0;
    a %= mod;

    while (b > 0) {
        if (b & 1) {
            result = (result >= mod - a)
                     ? result - (mod - a)
                     : result + a;
        }

        a = (a >= mod - a)
            ? a - (mod - a)
            : a + a;

        b >>= 1;
    }

    return result;
}

// Overflow-safe modular addition
ll addMod(ll a, ll b, ll mod) {
    return (a >= mod - b)
           ? a - (mod - b)
           : a + b;
}

// Modular exponentiation
ll power(ll a, ll b, ll mod) {
    ll result = 1;

    while (b > 0) {
        if (b & 1)
            result = mul(result, a, mod);

        a = mul(a, a, mod);
        b >>= 1;
    }

    return result;
}

// Miller-Rabin primality test
bool prime(ll n) {
    if (n < 2)
        return false;

    ll smallPrimes[] = {
        2, 3, 5, 7, 11, 13,
        17, 19, 23, 29, 31, 37
    };

    for (ll p : smallPrimes) {
        if (n % p == 0)
            return n == p;
    }

    ll d = n - 1;
    int s = 0;

    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    ll bases[] = {
        2, 325, 9375, 28178,
        450775, 9780504, 1795265022
    };

    for (ll a : bases) {
        if (a % n == 0)
            continue;

        ll x = power(a % n, d, n);

        if (x == 1 || x == n - 1)
            continue;

        bool ok = false;

        for (int r = 1; r < s; r++) {
            x = mul(x, x, n);

            if (x == n - 1) {
                ok = true;
                break;
            }
        }

        if (!ok)
            return false;
    }

    return true;
}

// GCD
ll gcdValue(ll a, ll b) {
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }

    return a;
}

// Pollard Rho
ll rho(ll n) {
    if (n % 2 == 0)
        return 2;

    if (n % 3 == 0)
        return 3;

    if (n <= 3)
        return n;

    static mt19937_64 rng(
        chrono::steady_clock::now().time_since_epoch().count()
    );

    while (true) {
        ll c = rng() % (n - 1) + 1;
        ll x = rng() % (n - 2) + 2;
        ll y = x;
        ll d = 1;

        auto f = [&](ll v) {
            return addMod(mul(v, v, n), c, n);
        };

        while (d == 1) {
            x = f(x);
            y = f(f(y));

            ll diff = (x >= y) ? x - y : y - x;

            d = gcdValue(diff, n);
        }

        if (d != n)
            return d;
    }
}

// Prime factorization
void factor(ll n, map<ll, int>& ans) {
    if (n == 1)
        return;

    if (prime(n)) {
        ans[n]++;
        return;
    }

    ll d = rho(n);

    factor(d, ans);
    factor(n / d, ans);
}

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    ll n;

    cout << "Enter number: ";

    if (!(cin >> n) || n < 1) {
        cout << "Invalid input\n";
        return 0;
    }

    map<ll, int> ans;

    factor(n, ans);

    cout << "\nPrime Factors:\n";

    for (map<ll, int>::iterator it = ans.begin();
         it != ans.end(); ++it) {

        cout << it->first << " ^ "
             << it->second << '\n';
    }

    return 0;
}
