#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using poly = vector<ll>;
const ll MOD = 1e9 + 7;

ll ModPow(ll a, int e)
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

ll Lagrange(const poly& y, ll x)
{
  int d = y.size() - 1;

  if (x <= d) return y[x];

  poly fac(d + 1, 1), invfac(d + 1, 1);
  for (int i = 1; i <= d; i++)
  {
    fac[i] = fac[i - 1] * i % MOD;
  }
  invfac[d] = ModPow(fac[d], MOD - 2);
  for (int i = d; i > 0; i--)
  {
    invfac[i - 1] = invfac[i] * i % MOD;
  }

  poly suff(d + 2, 1), pref(d + 2, 1);

  for (int i = 0; i <= d; i++)
  {
    pref[i + 1] = pref[i] * ((x - i) % MOD) % MOD;
  }
  for (int i = d; i > 0; i--)
  {
    suff[i] = suff[i + 1] * ((x - i) % MOD) % MOD;
  }

  ll ans = 0;

  for (int i = 0; i <= d; i++)  // d should be inclusive
  {
    ll numerator = pref[i] * suff[i + 1] % MOD;
    ll denominator = invfac[i] * invfac[d - i] % MOD;

    ll coef = numerator * denominator % MOD;
    if ((d - i) & 1) coef = MOD - coef;
    ans = (ans + (coef * y[i] % MOD)) % MOD;
  }
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ll n;
  int m, k;
  cin >> n >> m >> k;

  poly dp(k + m + 2, 0);
  for (int i = 1; i <= (k + m + 1); i++)
  {
    dp[i] = ModPow(i, k);
  }

  for (int i = 0; i < m; i++)
  {
    for (int j = 1; j <= (k + m + 1); j++)
    {
      dp[j] = (dp[j] + dp[j - 1]) % MOD;
    }
  }

  cout << Lagrange(dp, n);
}