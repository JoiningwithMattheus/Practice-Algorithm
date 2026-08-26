#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Point
{
  ll x, y;
};

struct segment
{
  Point a, b;
};

ll cross(Point a, Point b, Point c)
{
  ll x1 = b.x - a.x;
  ll y1 = b.y - a.y;
  ll x2 = c.x - a.x;
  ll y2 = c.y - a.y;
  return x1 * y2 - x2 * y1;
}

bool inside_box(Point a, Point b, Point p)
{
  return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

int sign(ll x)  // overflow
{
  if (x < 0) return -1;
  if (x > 0) return 1;
  return 0;
}

bool segments_intersect(segment s1, segment s2)
{
  Point a = s1.a, b = s1.b;
  Point c = s2.a, d = s2.b;

  int s1c = sign(cross(a, b, c));
  int s2c = sign(cross(a, b, d));
  int s3c = sign(cross(c, d, a));
  int s4c = sign(cross(c, d, b));

  if (s1c == 0 && inside_box(a, b, c)) return true;
  if (s2c == 0 && inside_box(a, b, d)) return true;
  if (s3c == 0 && inside_box(c, d, a)) return true;
  if (s4c == 0 && inside_box(c, d, b)) return true;

  return s1c * s2c < 0 && s3c * s4c < 0;
}

array<segment, 2> get_diagonals(array<Point, 4> p)
{
  int pairings[3][4] = {{0, 1, 2, 3}, {0, 2, 1, 3}, {0, 3, 1, 2}};

  for (auto& q : pairings)
  {
    int a = q[0], b = q[1], c = q[2], d = q[3];

    if (p[a].x + p[b].x == p[c].x + p[d].x && p[a].y + p[b].y == p[d].y + p[c].y)
      return {segment{p[a], p[b]}, segment{p[c], p[d]}};
  }
  return {segment{p[0], p[2]}, segment{p[1], p[3]}};
}

struct TwoSat
{
  int n;
  vector<vector<int>> g, gr;
  vector<int> comp, order;
  vector<bool> used;

  TwoSat(int n) : n(n), g(2 * n), gr(2 * n), comp(2 * n), used(2 * n)
  {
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

  void forbid(int i, int a, int j, int b)
  {
    int A = node(i, a);
    int B = node(j, b);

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
    order.clear();
    fill(used.begin(), used.end(), false);

    for (int i = 0; i < 2 * n; i++)
    {
      if (!used[i]) dfs1(i);
    }

    fill(comp.begin(), comp.end(), -1);

    int c = 0;
    for (int i = 2 * n - 1; i >= 0; i--)
    {
      int v = order[i];
      if (comp[v] == -1)
      {
        dfs2(v, c++);
      }
    }

    for (int i = 0; i < n; i++)
    {
      if (comp[node(i, 0)] == comp[node(i, 1)]) return false;
    }

    return true;
  }
};

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  while (cin >> n && n != 0)
  {
    vector<array<segment, 2>> diag(n);
    for (int i = 0; i < n; i++)
    {
      array<Point, 4> p;
      for (int j = 0; j < 4; j++)
      {
        cin >> p[j].x >> p[j].y;
      }

      diag[i] = get_diagonals(p);
    }

    TwoSat sat(n);

    for (int i = 0; i < n; i++)
    {
      for (int j = i + 1; j < n; j++)
      {
        for (int a = 0; a < 2; a++)
        {
          for (int b = 0; b < 2; b++)
          {
            if (segments_intersect(diag[i][a], diag[j][b])) sat.forbid(i, a, j, b);
          }
        }
      }
    }
    cout << (sat.satisfiable() ? "YES" : "NO");
    cout << "\n";
  }
}