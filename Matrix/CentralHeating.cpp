#include <bits/stdc++.h>
using namespace std;

const size_t N = 255;
int n;

void gauss(vector<bitset<N>> a, bitset<N>& ans)
{
  vector<int> where(n, -1);
  for (int c = 0, r = 0; c < n && r < n; c++)
  {
    for (int i = r; i < n; i++)
    {
      if (a[i][c])
      {
        swap(a[i], a[r]);
        break;
      }
    }

    if (!a[r][c])
    {
      continue;
    }

    where[c] = r;

    for (int i = 0; i < n; i++)
    {
      if (i != r && a[i][c]) a[i] ^= a[r];
    }
    r++;
  }

  for (int i = 0; i < n; i++)
  {
    if (where[i] != -1)
    {
      ans[i] = a[where[i]][n];
    }
  }
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n;
  vector<bitset<N>> a(n);
  for (int i = 0; i < n; i++)
  {
    int x;
    while (cin >> x && x != -1)
    {
      x--;
      a[x][i] = 1; // gaussian algo implem is for col
    }
    a[i][n] = 1;
  }

  bitset<N> ans(0);
  gauss(a, ans);

  for (int i = 0; i < n; i++)
  {
    if (ans[i])
    {
      cout << i + 1 << " ";
    }
  }
}