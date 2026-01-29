#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int maxn = 1e6 + 7;
const ll INFLL = -9e18;

struct Line
{
    ll m, b;
    Line(ll _m = 0, ll _b = INFLL) : m(_m), b(_b) {}
    ll eval(ll x)
    {
        return m * x + b;
    }
};

vector<Line> tree;

void add_line(Line nw, ll l, ll r, int v = 1)
{
    ll mid = (l + r) >> 1;
    bool m = tree[v].eval(mid) < nw.eval(mid);
    bool lef = tree[v].eval(l) < nw.eval(l);
    if (m)
    {
        swap(tree[v], nw);
    }
    // swap before return;
    if (r - l == 1)
        return;
    if (lef != m)
    {
        add_line(nw, l, mid, 2 * v);
    }
    else
    {
        add_line(nw, mid, r, 2 * v + 1);
    }
}

ll query(ll x, ll l, ll r, int v = 1)
{
    ll mid = (l + r) >> 1;
    ll res = tree[v].eval(x);
    if (r - l == 1)
    {
        return res;
    }
    if (x < mid)
    {
        return max(res, query(x, l, mid, 2 * v)); // max not min
    }
    else
    {
        return max(res, query(x, mid, r, 2 * v + 1));
    }
}

int main()
{
    int n;
    cin >> n;
    vector<ll> a(n), pref(n + 1, 0);
    ll base = 0;
    ll mina = LLONG_MAX, maxa = LLONG_MIN;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        mina = min(a[i], mina);
        maxa = max(a[i], maxa);
        pref[i + 1] = a[i] + pref[i];
        base += a[i] * (i + 1);
    }
    maxa++; // The tree is half open
    ll L = maxa - mina + 10;

    ll ans = 0;

    tree.assign(4 * L, Line(0, INFLL)); // resize does not overwrite

    for (int i = n - 1; i >= 0; i--)
    {
        add_line({i + 1, -pref[i + 1]}, mina, maxa);
        ans = max(ans, query(a[i], mina, maxa) - a[i] * (i + 1) + pref[i + 1]);
    }

    tree.assign(4 * L, Line(0, INFLL)); // vector of LINE

    for (int i = 0; i < n; i++)
    {
        add_line({i + 1, -pref[i]}, mina, maxa);                            // sum_l-1 not l
        ans = max(ans, query(a[i], mina, maxa) - a[i] * (i + 1) + pref[i]); // r already counted
    }
    cout << base + ans;
}