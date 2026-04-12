#include <bits/stdc++.h>
using namespace std;
int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  while (test--)
  {
    string s;
    cin >> s;
    int n = s.length();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++)
    {
      int j = pi[i - 1];
      while (j > 0 && s[i] != s[j]) j = pi[j - 1];
      if (s[i] == s[j]) j++;
      pi[i] = j;
    }
    int p = n - pi[n - 1];
    int start = n % p;

    auto sub = s.substr(0, p);

    for (int i = 0; i < 8; i++)
    {
      cout << sub[(start++) % p];
    }
    cout << "...\n";
  }
}