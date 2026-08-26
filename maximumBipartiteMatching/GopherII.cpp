#include <bits/stdc++.h>
using namespace std;

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, s, v;
  while (cin >> n >> m >> s >> v)  // many cases
  {
    vector<pair<double, double>> gopher(n), hole(m);

    for (auto& x : gopher) cin >> x.first >> x.second;
    for (auto& x : hole) cin >> x.first >> x.second;

    double distance = s * v;  // unsure int or not

    vector<vector<int>> g(n);
    for (int i = 0; i < n; i++)
    {
      auto x = gopher[i].first, y = gopher[i].second;
      for (int j = 0; j < m; j++)
      {
        auto u = hole[j].first, v = hole[j].second;
        auto dis = sqrt((x - u) * (x - u) + (y - v) * (y - v));
        if (dis <= distance)
        {
          g[i].push_back(j);
        }
      }
    }

    vector<bool> used(n, false), used1(n, false);  // different array for different usage
    vector<int> mt(m, -1);

    function<bool(int)> try_kuhn = [&](int v)
    {
      if (used[v]) return false;
      used[v] = true;
      for (int to : g[v])
      {
        if (mt[to] == -1 || try_kuhn(mt[to]))  // mt[to] -> n gophers, not holes
        {
          mt[to] = v;
          return true;
        }
      }
      return false;
    };

    for (int v = 0; v < n; v++)
    {
      for (int to : g[v])
      {
        if (mt[to] == -1)
        {
          mt[to] = v;
          used1[v] = true;  // used1 for gophers
          break;
        }
      }
    }

    for (int v = 0; v < n; v++)
    {
      if (used1[v]) continue;
      used.assign(n, false);
      try_kuhn(v);
    }

    int ans = 0;

    for (int i = 0; i < m; i++)
    {
      if (mt[i] != -1) ans++;  // should be counting matched holes to substract
    }

    cout << n - ans << "\n";  // asking for gophers, not holes
  }
}
