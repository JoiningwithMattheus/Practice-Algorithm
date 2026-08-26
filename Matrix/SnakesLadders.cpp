#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define matrix vector<vector<double>>
const double EPS = 1e-9;

int N;

vector<double> Gaussian(matrix& A)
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

    for (int j = c; j <= n; j++)
    {
      A[r][j] /= div;
    }

    for (int i = 0; i < n; i++)
    {
      if (i == r) continue;
      if (A[i][c] == 0) continue;
      double factor = A[i][c];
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
  int W, H, S;
  vector<int> jump;
  while (cin >> W >> H >> S)
  {
    N = W * H;
    jump.assign(N + 1, 0);
    for (int i = 0; i < S; i++)
    {
      int u, v;
      cin >> u >> v;
      jump[u] = v;
    }

    int vars = N - 1;

    matrix A(vars, vector<double>(N, 0));

    for (int i = 1; i < N; i++)
    {
      int r = i - 1;

      if (jump[i] != 0)
      {
        A[r][i - 1] = 1;
        if (jump[i] != N)
        {
          A[r][jump[i] - 1]--;
        }
        A[r][vars] = 0;
      }
      else
      {
        A[r][i - 1] = 1;

        for (int d = 1; d <= 6; d++)
        {
          int x = i + d;
          if (x > N)
          {
            x = N - (x - N);
          }

          if (jump[x] != 0)
          {
            x = jump[x];
          }

          if (x != N)
          {
            A[r][x - 1] -= 1.0 / 6.0;
          }
        }

        A[r][vars] = 1;
      }
    }
    auto E = Gaussian(A);
    cout << fixed << setprecision(8) << E[0] << "\n";
  }
}