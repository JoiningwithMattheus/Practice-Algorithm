#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;
int n, m, k;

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

  vector<ll> fac(d + 1, 1), invfac(d + 1, 1);
  for (int i = 2; i <= d; i++)
  {
    fac[i] = fac[i - 1] * i % MOD;
  }
  invfac[d] = ModPow(fac[d], MOD - 2);

  for (int i = d; i > 1; i--)
  {
    invfac[i - 1] = invfac[i] * i % MOD;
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
    ll denomenator = invfac[i] * invfac[d - i] % MOD;

    ll coef = numerator * denomenator % MOD;
    if ((d - i) & 1) coef = MOD - coef;
    ans = (ans + y[i] * coef % MOD + MOD) % MOD;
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
    cin >> m >> n >> k;

    int d = m + k;
    vector<ll> y(d + 1);
    for (int i = 0; i <= d; i++)
    {
      y[i] = ModPow(i, k);
    }

    for (int step = 1; step <= m; step++)
    {
      for (int i = 1; i <= d; i++)
      {
        y[i] = (y[i] + y[i - 1]) % MOD;
      }
    }
    cout << Lagrange(y, n) << "\n";
  }
}

/*
For fixed m and k, the function

g(n) = f(m, n, k)
is a polynomial in n.

Its degree is:

degree = m + k
Why?

f(0, n, k) = n^k
has degree k.

Every time you do:

f(m, n, k) = sum i = 0 to n of f(m - 1, i, k)
you take a prefix sum of a polynomial. Prefix sum increases degree by 1.

So after m prefix sums:

degree = k + m

*/