#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
vector<ll> a, b;

typedef complex<ll> point;

inline i128 dot128(const point &a, const point &b)
{
    return (i128)a.real() * b.real() + (i128)a.imag() * b.imag();
}
inline i128 cross128(const point &a, const point &b)
{
    return (i128)a.real() * b.imag() - (i128)a.imag() * b.real();
}

// ll dot(point a, point b)
// {
//     return (conj(a) * b).real();
// }

// ll cross(point a, point b)
// {
//     return (conj(a) * b).imag();
// }

vector<point> hull, vecs;

void add_line(ll k, ll b)
{
    point nw = {k, b};
    while (!vecs.empty() && dot128(vecs.back(), nw - hull.back()) > 0)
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

ll get(ll x)
{
    point q = {x, 1};
    auto it = lower_bound(vecs.begin(), vecs.end(),
                          q, [](point a, point b)
                          { return cross128(a, b) > 0; });
    return dot128(q, hull[it - vecs.begin()]);
}

int main()
{
    int n;
    cin >> n;
    a.assign(n, 0);
    b.assign(n, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
    }
    vector<i128> dp(n + 1, 0);
    add_line(b[0], dp[0]);
    // dp[1] = get(a[0]);
    for (int i = 1; i < n; i++)
    {
        dp[i] = get(a[i]);
        add_line(b[i], dp[i]);
    }
    // for (int i = 0; i < n; i++)
    // {
    //     cout << dp[i] << " ";
    // }
    i128 ans = dp[n - 1];
    if (ans == 0)
    {
        cout << "0\n";
        return 0;
    }
    string s;
    while (ans > 0)
    {
        int d = (int)(ans % 10);
        s.push_back(char('0' + d));
        ans /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s << '\n';
}