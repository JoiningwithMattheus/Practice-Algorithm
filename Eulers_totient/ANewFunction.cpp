#include <bits/stdc++.h>
using namespace std;

const int maxn = 2e6 + 5;
vector<int> phi(maxn), depth(maxn);

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  for (int i = 0; i < maxn; i++)
  {
    phi[i] = i;
  }

  for (int i = 2; i < maxn; i++)
  {
    if (phi[i] == i)
    {
      for (int j = i; j < maxn; j += i)
      {
        phi[j] -= phi[j] / i;
      }
    }
  }

  depth[1] = 0;

  for (int i = 2; i < maxn; i++)
  {
    depth[i] = depth[phi[i]] + 1;
  }

  vector<long long> pref(maxn, 0);

  for (int i = 2; i < maxn; i++)
  {
    pref[i] = pref[i - 1] + depth[i];
  }

  int N;
  cin >> N;
  while (N--)
  {
    int m, n;
    cin >> m >> n;
    cout << pref[n] - pref[m - 1] << "\n";
  }
}