#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INFLL = -9e18;
// struct Line
// {
//     ll m, b;
//     Line(ll _m = 0, ll _b = INFLL) : m(_m), b(_b) {}
//     ll eval(ll x)
//     {
//         return m * x + b;
//     }
//     ll operator+(const Line &a)
//     {
//         return a.m * m + a.b + b;
//     }
//     Line operator+(const Line &a){

//     }
// };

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
    while (!vecs.empty() && dot(vecs.back(), (nw - hull.back())) <= 0)
    {
        hull.pop_back();
        vecs.pop_back();
    }

    if (!hull.empty())
    {
        vecs.push_back((point)(1i) * (nw - hull.back()));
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

vector<ll> a, S, P;

ll ans = 0;

void cdq(int l, int r)
{
    if (l == r)
    {
        ans = max(ans, a[l]);
        return;
    }
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);

    hull.clear();
    vecs.clear();
    hull.reserve(mid - l + 1);

    for (int i = l; i <= mid; i++)
    {
        add_line(-i, 1LL * (i)*S[i] - P[i]);
    }

    vector<pair<ll, int>> queries;
    queries.reserve(r - mid); // reserve not set by default
    for (int j = mid + 1; j <= r; j++)
    {
        queries.emplace_back(S[j + 1], j + 1);
    }

    sort(queries.begin(), queries.end());

    for (auto &q : queries)
    {
        ll x = q.first;
        int idx = q.second;
        ans = max(ans, query(x) + P[idx]);
    }
}

int main()
{
    int n;
    cin >> n;
    a.assign(n, 0);
    S.assign(n + 1, 0);
    P.assign(n + 1, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        S[i + 1] = S[i] + a[i];
        P[i + 1] = P[i] + a[i] * (i + 1);
    }
    cdq(0, n - 1);
    cout << ans;
}