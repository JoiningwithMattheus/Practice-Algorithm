#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;

long long n;
int k;

ll ModPow(ll a, ll e)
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

ll Lagrange(vector<ll>& y, ll x)
{
  int d = y.size() - 1;
  if (x <= d) return y[x];
  x = x % MOD;  // this should not affect the base case

  vector<ll> fac(d + 1, 1), invfac(d + 1, 1);
  for (int i = 2; i <= d; i++)
  {
    fac[i] = fac[i - 1] * i % MOD;
  }

  invfac[d] = ModPow(fac[d], MOD - 2);

  for (int i = d - 1; i >= 1; i--)
  {
    invfac[i] = invfac[i + 1] * (i + 1) % MOD;
  }

  vector<ll> pref(d + 2, 1), suff(d + 2, 1);

  for (int i = 0; i <= d; i++)
  {
    pref[i + 1] = pref[i] * (x - i + MOD) % MOD;
  }

  for (int i = d; i > 0; i--)
  {
    suff[i] = suff[i + 1] * (x - i + MOD) % MOD;
  }

  ll ans = 0;

  for (int i = 0; i <= d; i++)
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

  int test;
  cin >> test;
  while (test--)
  {
    cin >> n >> k;
    vector<ll> S;
    ll tmpn = n;
    for (ll j = 2; j * j <= tmpn; j++)
    {
      if (tmpn % j == 0)
      {
        S.push_back(j);
        while (tmpn % j == 0) tmpn /= j;
      }
    }

    if (tmpn > 1) S.push_back(tmpn);  // very important

    vector<ll> F(k + 2, 0);  // 0, not 1

    for (int i = 1; i <= (k + 1); i++)
    {
      F[i] = (F[i - 1] + ModPow(i, k)) % MOD;  // the MOD should be overall
    }

    ll ans = 0;

    int s = S.size();
    vector<ll> prod(1 << s, 1);
    for (int mask = 1; mask < (1 << s); mask++)
    {
      int bit = __builtin_ctz(mask);
      int prev = mask ^ (1 << bit);

      prod[mask] = prod[prev] * S[bit];
    }

    for (int mask = 0; mask < (1 << s); mask++)
    {
      ll d = prod[mask];
      int cnt = __builtin_popcount(mask);

      ll contribution = ModPow(d % MOD, k) * Lagrange(F, n / d) % MOD;

      if (cnt % 2)
        ans = (ans - contribution + MOD) % MOD;
      else
        ans = (ans + contribution) % MOD;
    }

    cout << (ans + MOD) % MOD << "\n";
  }
}