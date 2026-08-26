#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using poly = vector<long long>;
const ll MOD = 104857601;
const ll G = 3;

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

void ntt(poly& a, bool inv)
{
  int n = a.size();
  int lg = 1;
  while ((1 << lg) < n) lg++;
  vector<int> rev(n, 0);
  for (int i = 0; i < n; i++)
  {
    rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
    if (i < rev[i])
    {
      swap(a[i], a[rev[i]]);
    }
  }
  for (int len = 2; len <= n; len <<= 1)
  {
    ll wlen = ModPow(G, (MOD - 1) / len);
    if (inv)
    {
      wlen = ModPow(wlen, MOD - 2);
    }
    for (int i = 0; i < n; i += len)
    {
      ll w = 1;
      int half = len / 2;
      for (int j = i; j < (half + i); j++)
      {
        auto u = a[j];
        auto v = a[j + half] * w % MOD;
        a[j] = (u + v) % MOD;
        a[j + half] = (u - v + MOD) % MOD;
        w = w * wlen % MOD;
      }
    }
  }

  if (inv)
  {
    ll inv_n = ModPow(n, MOD - 2);
    for (auto& x : a)
    {
      x = x * inv_n % MOD;
    }
  }
}

poly MUL(poly& a, poly& b)
{
  int n = a.size() + b.size() - 1;
  int sz = 1;
  while (sz < n) sz <<= 1;
  poly fa(sz, 0), fb(sz, 0);
  for (int i = 0; i < (int)a.size(); i++)
  {
    fa[i] = a[i];
  }
  for (int i = 0; i < (int)b.size(); i++)
  {
    fb[i] = b[i];
  }
  ntt(fa, false);
  ntt(fb, false);
  for (int i = 0; i < sz; i++)  // all sz
  {
    fa[i] = fa[i] * fb[i] % MOD;
  }
  ntt(fa, true);
  fa.resize(n);
  return fa;
}

poly take_even(const poly& a, bool even)
{
  poly r;
  for (int i = (even ? 0 : 1); i < (int)a.size(); i += 2)
  {
    r.push_back(a[i]);
  }
  return r;
}

poly negate_odd(const poly& q)
{
  poly r = q;
  for (int i = 1; i < (int)r.size(); i += 2)
  {
    r[i] = (MOD - r[i]) + MOD;
    r[i] %= MOD;
  }
  return r;
}

void trim(poly& a)
{
  while (!a.empty() && a.back() == 0) a.pop_back();
  if (a.empty()) a.push_back(0);
}

ll bostan_mori(poly P, poly Q, ll n)
{
  while (n)
  {
    auto Qneg = negate_odd(Q);
    auto U = MUL(P, Qneg);
    auto V = MUL(Q, Qneg);

    if (n & 1)
      P = take_even(U, false);
    else
      P = take_even(U, true);

    Q = take_even(V, true);
    trim(P);
    trim(Q);
    n >>= 1;
  }
  return (P[0] % MOD);
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ll k, n;
  cin >> k >> n;
  poly a(k), c(k);
  for (auto& x : a)
  {
    cin >> x;
  }
  for (auto& x : c)
  {
    cin >> x;
  }
  poly P(k), Q(k + 1);
  Q[0] = 1;
  for (int i = 1; i <= k; i++)
  {
    Q[i] = MOD - c[i - 1];  // c is 0 index-based
  }

  for (int i = 0; i < k; i++)
  {
    ll val = a[i];
    for (int j = 1; j <= i; j++)
    {
      val = (val - c[j - 1] * a[i - j]) % MOD;
    }
    P[i] = (val + MOD) % MOD;
  }

  cout << bostan_mori(P, Q, n - 1) % MOD;
}