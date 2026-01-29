#include <bits/stdc++.h>
using namespace std;
using ll = long long;

typedef complex<ll> point;

ll dot(point a, point b)
{
    return (conj(a) * b).real();
}

ll cross(point a, point b)
{
    return (conj(a) * b).imag();
}

vector<point> hull, vecs;

void add_line(ll k, ll b)
{
    point nw = {k, b};
    while (!vecs.empty() && dot(vecs.back(), nw - hull.back()) > 0)
    {
        hull.pop_back();
        vecs.pop_back();
    }
    if (!hull.empty())
    {
        vecs.push_back(point(1i) * (nw - hull.back()));
    }
    hull.push_back(nw);
}

ll query(ll x)
{
    point q = {x, 1};
    auto it = lower_bound(vecs.begin(), vecs.end(), q, [](point a, point b)
                          { return cross(a, b) < 0; });
    return dot(q, hull[it - vecs.begin()]);
}

int main()
{
    int n;
    cin >> n;
    ll a, b, c;
    cin >> a >> b >> c;
    vector<ll> x(n), pre(n + 1, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> x[i];
        pre[i + 1] = pre[i] + x[i];
    }
    vector<ll> dp(n + 1, 0);
    add_line(0, 0);
    for (int i = 0; i < n; i++)
    {
        dp[i + 1] = query(pre[i + 1]) + a * pre[i + 1] * pre[i + 1] + b * pre[i + 1] + c;
        add_line(-2 * a * pre[i + 1], a * pre[i + 1] * pre[i + 1] - b * pre[i + 1] + dp[i + 1]);
        // cout << dp[i] << " ";
    }
    cout << dp[n];
}