#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using poly = vector<ll>;
const int MOD = 19999999;
const int r = 140;

// Unnecessary because r is only 140, while n can be up to 1e7
// poly fac(r + 1), invfac(r + 1);

// ll C(int n, int k)
// {
//   return fac[n] * invfac[n - k] * invfac[k];
// }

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

ll normalization(ll x)  // pay attention to the name, norm in complex is sum of square of real and imag
{
  x %= MOD;
  if (x < 0) x += MOD;
  return x % MOD;
}

ll C(int n, int k)
{
  if (k < 0 || k > n) return 0;

  ll res = 1;
  for (int i = 0; i < k; i++)  // k not n
  {
    res = res * 1LL * (n - i) % MOD;
    res = res * ModPow(i + 1, MOD - 2) % MOD;
  }
  return res;
}

int show(int x)
{
  if (x > 9999999)
  {
    x -= MOD;
  }
  return x;
}

void trim(poly& p)
{
  while (!p.empty() && p.back() == 0) p.pop_back();
}

poly addPoly(poly a, const poly& b)
{
  if (a.size() < b.size()) a.resize(b.size());
  for (int i = 0; i < (int)b.size(); i++)
  {
    a[i] = normalization(a[i] + b[i]);
  }
  trim(a);
  return a;
}

poly mulPoly(const poly& a, const poly& b)
{
  if (a.empty() || b.empty()) return {};
  poly c(a.size() + b.size() - 1, 0);
  for (int i = 0; i < (int)a.size(); i++)
  {
    for (int j = 0; j < (int)b.size(); j++)
    {
      c[i + j] = (c[i + j] + a[i] * b[j] % MOD) % MOD;
    }
  }
  trim(c);
  return c;
}

poly divRemainder(poly a, poly b)
{
  trim(a);
  trim(b);
  if (b.empty()) return a;

  int invLead = ModPow(b.back(), MOD - 2);

  while (!a.empty() && a.size() >= b.size())
  {
    int shift = a.size() - b.size();
    int coef = a.back() * invLead % MOD;
    for (int i = 0; i < (int)b.size(); i++)
    {
      a[i + shift] = normalization(a[i + shift] - coef * b[i]);
    }
    trim(a);
  }
  return a;
}

poly gcdPoly(poly a, poly b)
{
  trim(a);
  trim(b);
  while (!b.empty())
  {
    poly r = divRemainder(a, b);
    a = b;
    b = r;
  }

  if (!a.empty())
  {
    int invLead = ModPow(a.back(), MOD - 2);
    for (auto& x : a)
    {
      x = normalization(x * invLead);
    }
  }
  trim(a);
  return a;
}

int coefficient(int k, int alpha, int m)
{
  ll res = 0;
  for (int i = 0; i <= k; i++)
  {
    ll a = C(alpha, i);
    ll b = C(m - alpha, k - i);

    ll term = a * b % MOD;

    if (i % 2)
      res = normalization(res - term);
    else
      res = normalization(res + term);
  }

  if ((m + k + alpha + 1) & 1) res = normalization(-res);
  return res;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  int m = n - 1;
  vector<int> got;
  vector<int> q;
  for (int i = 129; i < 139; i++)
  {
    q.push_back(i);
    cout << "? " << i << endl;
    int c;
    cin >> c;
    got.push_back(normalization(c));
  }

  //   fac[0] = 1;
  //   for (int i = 1; i <= r; i++)
  //   {
  //     fac[i] = fac[i - 1] * i % MOD;
  //   }
  //   invfac[r] = ModPow(fac[r], MOD - 2);
  //   for (int i = r; i > 0; i--)
  //   {
  //     invfac[i - 1] = invfac[i] * i % MOD;
  //   }

  vector<poly> chooseX(r + 1), chooseMX(r + 1);
  chooseX[0] = {1};
  chooseMX[0] = {1};

  for (int i = 1; i <= r; i++)
  {
    poly factorX = {MOD - (i - 1), 1};
    chooseX[i] = mulPoly(factorX, chooseX[i - 1]);

    auto inv = ModPow(i, MOD - 2);

    for (auto& x : chooseX[i])
    {
      x = x * inv % MOD;
    }

    poly factorMX = {normalization((ll)(m - (i - 1))), MOD - 1};
    chooseMX[i] = mulPoly(factorMX, chooseMX[i - 1]);

    for (auto& x : chooseMX[i])
    {
      x = x * inv % MOD;
    }
  }

  int alpha = -1;
  for (int parity = 0; parity <= 1; parity++)
  {
    poly g;
    for (int i = 0; i < (int)q.size(); i++)
    {
      int section = q[i];
      int k = section - 1;

      poly p;

      for (int i = 0; i <= k; i++)
      {
        poly term = mulPoly(chooseX[i], chooseMX[k - i]);

        if (i % 2)
        {
          for (auto& x : term)
          {
            x = normalization(-x);
          }
        }
        p = addPoly(p, term);  // p = addpoly
      }

      int sign = 1;
      if ((m + k + parity + 1) & 1) sign = -sign;

      int target = got[i];
      if (sign == -1) target = normalization(-target);

      if (p.empty()) p.resize(1);
      p[0] = normalization(p[0] - target);
      trim(p);

      if (i == 0)
        g = p;
      else
        g = gcdPoly(g, p);
    }
    // cerr << g.size() << "\n";
    if (g.size() == 2)
    {
      int candidate = normalization(-g[0]);

      //   cerr << "candidate = " << candidate << "\n";
      //   cerr << "parity = " << parity << "\n";
      //   cerr << "m = " << m << "\n";

      if (candidate >= 0 && candidate <= m && candidate % 2 == parity)
      {
        alpha = candidate;
        break;
      }
    }
  }

  //   cerr << "alpha = " << alpha << "\n";
  cout << "!";
  for (int i = 0; i < 128; i++)  // 1 not 0
  {
    int ans = coefficient(i, alpha, m);
    cout << " " << show(ans);
  }
  cout << "\n";
}