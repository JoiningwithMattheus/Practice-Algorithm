#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

ll binPow(ll a, ll e)
{
  ll r = 1;
  while (e)
  {
    if (e & 1) r = r * a % MOD;
    a = a * a % MOD;
    e >>= 1;
  }
  return r;
}

ll modInv(ll x)
{
  return binPow(x, MOD - 2);
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<int> L(m), R(m);
  for (int i = 0; i < m; i++)
  {
    cin >> L[i] >> R[i];
  }

  vector<pair<int, int>> seg(m);
  for (int i = 0; i < m; i++)
  {
    seg[i] = {L[i], R[i]};
  }

  sort(seg.begin(), seg.end());

  vector<vector<ll>> dp(n + 1, vector<ll>(m + 1, 0));
  dp[0][0] = 1;

  int used = 0;

  for (auto [l, r] : seg)
  {
    vector<vector<ll>> ndp(n + 1, vector<ll>(m + 1, 0));

    for (int j = 0; j <= n; j++)
    {
      for (int k = 0; k <= used; k++)
      {
        ll val = dp[j][k];
        if (val == 0) continue;

        ndp[j][k] = (ndp[j][k] + val) % MOD;

        if (j < l - 1)
        {
          continue;
        }

        int nj;
        if (j <= r)
        {
          nj = r;
        }
        else
        {
          nj = j;
        }

        ndp[nj][k + 1] = (ndp[nj][k + 1] + val) % MOD;
      }
    }

    dp.swap(ndp);
    used++;
  }

  vector<ll> fact(m + 1, 1), invFact(m + 1, 1);
  for (int i = 1; i <= m; i++)
  {
    fact[i] = fact[i - 1] * i % MOD;
  }
  invFact[m] = modInv(fact[m]);
  for (int i = m; i >= 1; i--)
  {
    invFact[i - 1] = invFact[i] * i % MOD;
  }

  auto C = [&](int x, int y) -> ll
  {
    if (y < 0 || y > x) return 0;
    return fact[x] * invFact[y] % MOD * invFact[x - y] % MOD;
  };

  ll finalAns = 0;
  for (int i = 0; i < m; i++)
  {
    ll total = C(m, i);
    ll ans = ((total - dp[n][i] % MOD) + MOD) % MOD;

    ans = ans * modInv(total) % MOD;
    ans = ans * m % MOD;
    ans = ans * modInv(m - i) % MOD;
    finalAns = (finalAns + ans) % MOD;
  }

  cout << finalAns << "\n";
}
