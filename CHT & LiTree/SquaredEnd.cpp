#include <bits/stdc++.h>
using namespace std;

using ll = long long;
typedef complex<ll> point;

ll dot(point a, point b)
{
    return (conj(a) * b).real();
}

ll f(point a, ll x)
{
    return dot(a, {x, 1});
}

const int maxn = 1e6 + 10;

point line[4 * maxn];

void add_line(point nw, ll v = 1, ll l = 0, ll r = maxn)
{
    int mid = (l + r) >> 1;
    bool lef = f(nw, l) < f(line[v], l);
    bool m = f(nw, mid) < f(line[v], mid);

    if (m)
    {
        swap(line[v], nw);
    }

    if (r - l == 1)
    {
        return;
    }
    else if (lef != m)
    {
        add_line(nw, 2 * v, l, mid);
    }
    else
    {
        add_line(nw, 2 * v + 1, mid, r);
    }
}

ll get(ll x, ll v = 1, ll l = 0, ll r = maxn)
{
    int m = (l + r) >> 1;
    if (r - l == 1)
    {
        return f(line[v], x);
    }
    else if (x < m)
    {
        return min(f(line[v], x), get(x, 2 * v, l, m));
    }
    else
    {
        return min(f(line[v], x), get(x, 2 * v + 1, m, r));
    }
}

const ll INF = 1e12 + 10;

int main()
{
    int n, k;
    cin >> n >> k;
    ll arr[n];
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    vector<ll> dp_cur(n + 1, INF), dp_before(n + 1, INF);
    dp_before[0] = 0;
    while (k--)
    {
        fill(line, line + 4 * maxn, INF);
        fill(dp_cur.begin(), dp_cur.end(), INF);
        for (int i = 0; i < n; i++)
        {
            add_line({-2 * arr[i], arr[i] * arr[i] + dp_before[i]});
            ll best = get(arr[i]);
            dp_cur[i + 1] = best + arr[i] * arr[i];
        }
        dp_before = dp_cur;
    }
    std::cout << dp_before[n];
}