#include <bits/stdc++.h>
using namespace std;
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  const int maxn = 5e6 + 5;

  vector<unsigned long long> phi(maxn);  // long long is insufficient, only phi is enough (Memory limit exceeded)

  for (int i = 0; i < maxn; i++) phi[i] = i;

  for (int i = 2; i < maxn; i++)
    if (phi[i] == i)
    {
      for (int j = i; j < maxn; j += i)
      {
        phi[j] -= phi[j] / i;
      }
    }

  for (int i = 2; i < maxn; i++)
  {
    phi[i] = phi[i - 1] + phi[i] * phi[i];
  }

  int test;
  cin >> test;
  for (int i = 1; i <= test; i++)
  {
    int a, b;
    cin >> a >> b;
    cout << "Case " << i << ": " << phi[b] - phi[a - 1] << "\n";
  }
}