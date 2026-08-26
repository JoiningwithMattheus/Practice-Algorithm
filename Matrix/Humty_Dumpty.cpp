#include <bits/stdc++.h>
using namespace std;
const int n = 8;
using matrix = vector<vector<double>>;
matrix A(n, vector<double>(n));
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  auto prob = A;
  double total = 0;
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n; j++)
    {
      cin >> A[i][j];
    }
  }
  auto weight = A;
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n; j++)
    {
      double w = 0;
      for (int ni = -1; ni <= 1; ni++)
      {
        for (int nj = -1; nj <= 1; nj++)
        {
          if (ni == 0 && nj == 0) continue;
          int x = ni + i;
          int y = nj + j;
          if (x >= 0 && y <= (n - 1) && x <= (n - 1) && (y >= 0))
          {
            w += A[x][y];
          }
        }
      }
      weight[i][j] = w * A[i][j];
      total += weight[i][j];
    }
  }

  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n; j++)
    {
      cout << fixed << setprecision(12) << weight[i][j] / total << " ";
    }
    cout << "\n";
  }
}