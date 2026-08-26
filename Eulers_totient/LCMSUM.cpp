#include <bits/stdc++.h>
using namespace std;

const int maxn = 1e6 + 4;

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<int> phi(maxn, 0);
  for (int i = 1; i < maxn; i++)
  {
    phi[i] = i;
  }
  for (int i = 2; i < maxn; i++)
  {
    if (phi[i] == i)
      for (int j = i; j < maxn; j += i)
      {
        phi[j] -= phi[j] / i;
      }
  }

  //   for (int i = 0; i < 10; i++)
  //   {
  //     cout << phi[i] << "\n";
  //   }

  int test;
  cin >> test;
  while (test--)
  {
    int n;
    cin >> n;

    vector<int> d;
    for (int i = 1; i * i <= n; i++)
    {
      if (n % i == 0)
      {
        d.push_back(i);
        d.push_back(n / i);
      }
    }

    sort(d.begin(), d.end());
    d.erase(unique(d.begin(), d.end()), d.end());
    long long ans = 0;
    for (int div : d)
    {
      ans += 1LL * div * phi[div];
    }

    ans++;
    cout << 1LL * n * ans / 2 << "\n";
  }
}