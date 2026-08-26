#include <bits/stdc++.h>
using namespace std;

struct TwoSat
{
  int n;
  vector<vector<int>> g, gr;
  vector<int> order, comp;
  vector<bool> used;

  TwoSat(int n) : n(n), g(2 * n), gr(2 * n), comp(2 * n), used(2 * n)
  {
  }

  int add_variable()
  {
    int id = n++;
    g.resize(2 * n);
    gr.resize(2 * n);
    comp.resize(2 * n);
    used.resize(2 * n);
    return id;
  }

  int node(int var, int val)
  {
    return 2 * var + val;
  }

  int opposite(int v)
  {
    return v ^ 1;
  }

  void add_implication(int u, int v)
  {
    g[u].push_back(v);
    gr[v].push_back(u);
  }

  void imply(int a, int va, int b, int vb)
  {
    add_implication(node(a, va), node(b, vb));
  }

  void forbid(int a, int i, int b, int j)
  {
    int A = node(a, i);
    int B = node(b, j);

    add_implication(A, opposite(B));
    add_implication(B, opposite(A));
  }

  void dfs1(int v)
  {
    used[v] = true;
    for (int to : g[v])
    {
      if (!used[to]) dfs1(to);
    }
    order.push_back(v);
  }

  void dfs2(int v, int c)
  {
    comp[v] = c;
    for (int to : gr[v])
    {
      if (comp[to] == -1) dfs2(to, c);
    }
  }

  bool satisfiable()
  {
    fill(used.begin(), used.end(), false);
    for (int i = 0; i < 2 * n; i++)
    {
      if (!used[i]) dfs1(i);
    }

    int c = 1;
    fill(comp.begin(), comp.end(), -1);
    for (int i = 2 * n - 1; i >= 0; i--)
    {
      int v = order[i];
      if (comp[v] == -1) dfs2(v, c++);
    }

    for (int i = 0; i < n; i++)
    {
      if (comp[node(i, 0)] == comp[node(i, 1)]) return false;
    }
    return true;
  }
};

long long ind(int x, int y)
{
  return (1LL * x << 18) | y;  // k = 150000, 1LL
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--)
  {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int& x : a)
    {
      cin >> x;
      x--;
    }
    TwoSat ts(n - 1);
    // unordered_map<long long, int> check;  // int not bool
    // long long first_i = ind(a[0], a[1]);
    // check[first_i] = 1;
    // p.push_back(first_i);

    // for (int i = 1; i < n - 1; i++)
    // {
    //   long long index = ind(a[i], a[i + 1]);
    //   p.push_back(index);
    //   if (check[index] == 0)
    //     check[index] = i + 1;
    //   else
    //     ts.forbid(i, 1, check[index] - 1, 1);
    // }

    // long long last_i = ind(a[n - 2], a[n - 1]);
    // if (check[last_i] != 0) ts.forbid(n - 2, 1, check[last_i] - 1, 1);

    ts.forbid(0, 0, 0, 0);
    for (int i = 1; i < n - 1; i++)
    {
      ts.forbid(i - 1, 0, i, 0);
    }
    ts.forbid(n - 2, 0, n - 2, 0);

    vector<long long> ps(n - 1);

    vector<pair<long long, int>> occ;
    for (int i = 0; i < n - 1; i++)
    {
      ps[i] = ind(a[i], a[i + 1]);
      occ.push_back({ps[i], i});
    }

    sort(occ.begin(), occ.end());

    for (int l = 0; l < n - 1;)
    {
      int r = l;
      while (r < (n - 1) && occ[l].first == occ[r].first) r++;

      int m = r - l;  //[l, r)
      vector<int> p(m), s(m);
      for (int i = 0; i < m; i++)
      {
        p[i] = ts.add_variable();
        s[i] = ts.add_variable();
      }

      for (int i = 0; i < m; i++)
      {
        int y = occ[l + i].second;
        // yi -> p[i-1]
        if (i > 0) ts.imply(y, 1, p[i - 1], 1);
        // yi -> s[i+1]
        if (i + 1 < m) ts.imply(y, 1, s[i + 1], 1);

        // pi -> !yi
        ts.imply(p[i], 1, y, 0);

        // pi -> p[i-1]
        if (i > 0) ts.imply(p[i], 1, p[i - 1], 1);

        // si -> !yi
        ts.imply(s[i], 1, y, 0);

        // si -> s[i+1]
        if (i + 1 < m) ts.imply(s[i], 1, s[i + 1], 1);
      }

      l = r;  // reset the loop
    }

    if (ts.satisfiable())
      cout << "TAK\n";
    else
      cout << "NIE\n";
  }
}
