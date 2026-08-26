#include <bits/stdc++.h>
using namespace std;

const int MAXBIT = 60;  // the size
vector<long long> basis(MAXBIT, 0);

void insert(long long x)
{
  for (int b = MAXBIT; b >= 0; b--)
  {
    if (((x >> b) & 1) == 0) continue;

    if (basis[b] == 0)
    {
      basis[b] = x;
      return;
    }

    x = x ^ basis[b];
  }
  return;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  long long x;
  for (int i = 0; i < n; i++)
  {
    cin >> x;
    insert(x);
  }
  long long ans = 0;
  for (int b = MAXBIT; b >= 0; b--)
  {
    if ((ans ^ basis[b]) > ans)
    {
      ans ^= basis[b];
    }
  }
  cout << ans;
}