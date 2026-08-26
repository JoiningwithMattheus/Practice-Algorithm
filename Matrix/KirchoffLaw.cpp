#include <bits/stdc++.h>
using namespace std;

vector<double> Gaussian(vector<vector<double>>& A)
{
  int n = A.size();
  for (int c = 0, r = 0; c < n && r < n; r++, c++)
  {
    int pivot = r;
    for (int i = r; i < n; i++)
    {
      if (fabs(A[i][c]) > fabs(A[pivot][c]))
      {
        pivot = i;
      }
    }
    swap(A[r], A[pivot]);

    double div = A[r][c];
    for (int i = c; i <= n; i++)
    {
      A[r][i] /= div;
    }

    for (int i = 0; i < n; i++)
    {
      if (i == r) continue;
      if (A[i][c] == 0) continue;
      auto factor = A[i][c];
      for (int j = c; j <= n; j++)
      {
        A[i][j] -= factor * A[r][j];
      }
    }
  }
  vector<double> ans(n);
  for (int i = 0; i < n; i++)
  {
    ans[i] = A[i][n];
  }
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<tuple<int, int, double>> edges;
  for (int i = 0; i < m; i++)
  {
    int u, v;
    double r;
    cin >> u >> v >> r;
    edges.push_back({u, v, r});
  }

  int vars = n - 2;
  vector<vector<double>> A(vars, vector<double>(vars + 1, 0));

  auto id = [&](int i) { return i - 2; };

  for (auto [a, b, r] : edges)
  {
    double g = 1 / r;

    if (a != 1 && a != n)
    {
      int r = id(a);
      A[r][r] += g;

      if (b != n && b != 1)
      {
        A[r][id(b)] -= g;
      }
      else if (b == 1)
      {
        A[r][vars] += g;
      }
    }

    if (b != 1 && b != n)
    {
      int r = id(b);
      A[r][r] += g;

      if (a != n && a != 1)
      {
        A[r][id(a)] -= g;
      }
      else if (a == 1)
      {
        A[r][vars] += g;
      }
    }
  }

  vector<double> V(n + 1);
  V[1] = 1;
  V[n] = 0;
  auto V_n2 = Gaussian(A);
  for (int i = 2; i < n; i++)
  {
    V[i] = V_n2[i - 2];
  }

  double current = 0;
  for (auto [a, b, r] : edges)
  {
    if (a == 1)
    {
      current += (V[1] - V[b]) / r;
    }
    else if (b == 1)
    {
      current += (V[1] - V[a]) / r;
    }
  }

  cout << fixed << setprecision(2) << 1 / current;
}