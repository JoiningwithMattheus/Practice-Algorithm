#include <bits/stdc++.h>
using namespace std;
typedef complex<long long> point;
#define x real()
#define y imag()

long long dot(point a, point b)
{
    return (conj(a) * b).x;
}

long long cross(point a, point b)
{
    return (conj(a) * b).y;
}

vector<point> hull, vecs;
void add_line(long long k, long long b)
{
    point nw = {k, b};
    while (!vecs.empty() && dot(vecs.back(), nw - hull.back()) > 0)
    {
        hull.pop_back();
        vecs.pop_back();
    }
    const point I(0, 1);
    if (!hull.empty())
    {
        vecs.push_back(I * (nw - hull.back()));
    }
    hull.push_back(nw);
}

long long getVal(long long num)
{
    point query = {num, 1};
    auto it = lower_bound(vecs.begin(), vecs.end(),
                          query, [](point a, point b)
                          { return cross(a, b) > 0; });
    return dot(query, hull[it - vecs.begin()]); // vecs not hull, because lower bound is of vecs
}

int main()
{
    int n;
    cin >> n;
    vector<pair<long long, long long>> points(n), f;
    for (int i = 0; i < n; i++)
    {
        cin >> points[i].first >> points[i].second;
    }

    sort(points.begin(), points.end(),
         [](const pair<int, int> a, const pair<int, int> b)
         {
        if(a.first != b.first) return a.first < b.first;
        else return a.second > b.second; });

    for (auto &p : points)
    {
        while (!f.empty() && f.back().second <= p.second)
            f.pop_back();
        f.push_back(p);
    }

    int m = f.size();
    if (m == 0)
    {
        cout << 0 << "\n";
        return 1;
    }
    vector<long long> dp(m);
    hull.push_back({f[0].second, 0});
    for (int i = 0; i < m; i++)
    {
        dp[i] = getVal(f[i].first);
        if (i + 1 < m)
            add_line(f[i + 1].second, dp[i]);
    }
    // for (int i = 0; i < m; i++)
    // {
    //     cout << dp[i] << " ";
    // }
    cout << dp[m - 1];
}