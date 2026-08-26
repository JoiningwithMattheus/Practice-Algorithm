#include <bits/stdc++.h>
using namespace std;

int n, m, k;

using ll = long long;
const ll MOD = 1e9 + 7;

ll bin_pow(ll a, int e, int mod)
{
  ll r = 1;
  while (e)
  {
    if (e & 1) r = r * a % mod;
    a = a * a % mod;
    e >>= 1;
  }
  return r;
}

ll mod_inv(ll x, int mod)
{
  return bin_pow(x, mod - 2, mod);
}

int Gaussian_rank(vector<vector<ll>> A)
{
  int rank = 0;

  for (int c = 0; c < n; c++)
  {
    int pivot = -1;
    for (int r = rank; r < n; r++)
    {
      if (A[r][c] != 0)
      {
        pivot = r;
        break;
      }
    }
    if (pivot == -1) continue;

    swap(A[pivot], A[rank]);

    auto inv = mod_inv(A[rank][c], k);
    for (int j = c; j < n; j++)
    {
      A[rank][j] = A[rank][j] * inv % k;
    }

    for (int r = 0; r < n; r++)
    {
      if (r != rank && A[r][c] != 0)
      {
        auto factor = A[r][c];
        for (int j = c; j < n; j++)
        {
          A[r][j] = (A[r][j] - factor * A[rank][j]) % k;  // using ll to avoid overflowing
        }
      }
    }
    rank++;
  }
  return rank;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  for (int t = 1; t <= test; t++)
  {
    cin >> n >> m >> k;
    vector<vector<ll>> A(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
    {
      A[i][i] = 1;
    }
    while (m--)
    {
      int u, v;
      cin >> u >> v;
      u--, v--;
      A[u][v] = (A[u][v] - 1 + k) % k;  // + k to avoid negative modular
      A[v][u] = (A[v][u] - 1 + k) % k;
    }
    int rank = Gaussian_rank(A);
    // cout << rank << '\n';
    int free_variables = n - rank;
    cout << "Case " << t << ": " << bin_pow(k, free_variables, MOD) % MOD << "\n";
  }
}