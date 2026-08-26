#include <bits/stdc++.h>
using namespace std;

const int maxn = 1e6 + 5;
using ll = long long;

vector<ll> phi(maxn), f(maxn), ans(maxn);

void compute_phi()
{
  for (int i = 0; i < maxn; i++) phi[i] = i;

  for (int i = 2; i < maxn; i++)
  {
    if (phi[i] == i)
    {
      for (int j = i; j < maxn; j += i) phi[j] -= phi[j] / i;
    }
  }
}

void precompute()
{
  for (int i = 2; i < maxn; i++)
  {
    for (int j = i; j < maxn; j += i)
    {
      f[j] += 1LL * (j / i) * phi[i];
    }
  }

  for (int i = 2; i < maxn; i++)
  {
    ans[i] = ans[i - 1] + f[i];
  }
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  compute_phi();
  precompute();

  int n;
  while (cin >> n && n)
  {
    cout << ans[n] << "\n";
  }
}