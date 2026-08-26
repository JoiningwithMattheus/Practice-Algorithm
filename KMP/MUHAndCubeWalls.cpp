#include <bits/stdc++.h>
using namespace std;

vector<int> pref(const vector<int>& s)
{
  int n = s.size();
  vector<int> pi(n, 0);
  for (int i = 1; i < n; i++)
  {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}

vector<int> KMP(const vector<int>& txt, const vector<int>& pat)
{
  int m = pat.size();
  auto pi = pref(pat);
  vector<int> pos;
  int j = 0;
  for (int i = 0; i < (int)txt.size(); i++)
  {
    while (j > 0 && txt[i] != pat[j]) j = pi[j - 1];
    if (txt[i] == pat[j]) j++;
    if (j == m)
    {
      pos.push_back(i - m + 1);
      j = pi[j - 1];
    }
  }
  return pos;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<int> s(n), p(m);
  for (auto& x : s)
  {
    cin >> x;
  }
  for (auto& x : p)
  {
    cin >> x;
  }

  if (n == 1)
  {
    cout << 1;
  }
  else if (m == 1)
  {
    cout << n;
  }
  else
  {
    for (int i = 0; i < (n - 1); i++)
    {
      s[i] = s[i + 1] - s[i];
    }
    s.resize(n - 1);

    for (int i = 0; i < (m - 1); i++)
    {
      p[i] = p[i + 1] - p[i];
    }
    p.resize(m - 1);

    auto pos = KMP(s, p);
    cout << pos.size();
  }
}