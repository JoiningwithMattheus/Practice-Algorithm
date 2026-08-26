#include <iostream>
#include <vector>
using namespace std;

using ll = long long;
const ll MOD = 1e9+7;

int PopCount(int x)
{
  int cnt = 0;
  while (x)
  {
    cnt += x & 1;
    x >>= 1;
  }
  return cnt;
}

int Ctz(int x)
{
  int cnt = 0;
  while ((x & 1) == 0)
  {
    cnt++;
    x >>= 1;
  }
  return cnt;
}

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

ll Lagrange(vector<ll>& y, ll x)
{
  int d = y.size() - 1;
  if (x <= d) return y[x];
  x = x % MOD;

  vector<ll> fac(d + 1, 1), invfac(d + 1, 1);
  for (int i = 2; i <= d; i++)
  {
    fac[i] = fac[i - 1] * i % MOD;
  }

  invfac[d] = ModPow(fac[d], MOD - 2);
  for (int i = d; i > 0; i--)
  {
    invfac[i - 1] = invfac[i] * i % MOD;
  }

  vector<ll> pref(d + 2, 1), suff(d + 2, 1);
  for (int i = 0; i <= d; i++)
  {
    pref[i + 1] = pref[i] * (x - i) % MOD;
  }
  for (int i = d; i > 0; i--)
  {
    suff[i] = suff[i + 1] * (x - i) % MOD;
  }

  ll ans = 0;

  for (int i = 0; i <= d; i++)
  {
    ll nominator = pref[i] * suff[i + 1] % MOD;
    ll denominator = invfac[i] * invfac[d - i] % MOD;

    ll coef = nominator * denominator % MOD;
    if ((d - i) & 1) coef = MOD - coef;
    ans = (ans + coef * y[i] % MOD) % MOD;
  }
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int test;
  cin >> test;
  const int k = 4;
  while (test--)
  {
    int n;
    cin >> n;
    int tmpn = n;
    vector<int> S;
    for (int i = 2; i * i <= tmpn; i++)
    {
      if (tmpn % i == 0) S.push_back(i);
      while (tmpn % i == 0) tmpn /= i;
    }

    if (tmpn > 1) S.push_back(tmpn);

    int s = S.size();

    vector<int> prod(1 << s, 1);
    vector<ll> F(k + 2, 0);
    for (int i = 1; i <= (k + 1); i++) F[i] = (F[i - 1] + ModPow(i, k)) % MOD;
    for (int mask = 1; mask < (1 << s); mask++)
    {
      int bit = Ctz(mask);
      int prev = mask ^ (1 << bit);

      prod[mask] = prod[prev] * S[bit] % MOD;
    }

    ll ans = 0;

    for (int mask = 0; mask < (1 << s); mask++)
    {
      int d = prod[mask];
      int cnt = PopCount(mask);

      ll contribution = ModPow(d, k) * Lagrange(F, n / d) % MOD;

      if (cnt % 2)
        ans = (ans - contribution) % MOD;
      else
        ans = (ans + contribution) % MOD;
    }

    cout << (ans + MOD) % MOD << "\n";
  }
}