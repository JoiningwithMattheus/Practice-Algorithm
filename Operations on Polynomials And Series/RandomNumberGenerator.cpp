#include <bits/stdc++.h>
using namespace std;

static vector<int> prefix(const string& s)
{
  int n = s.size();
  vector<int> pi(n);
  for (int i = 1; i < n; i++)
  {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}

static bool KMP(const string& txt, const string& pat)
{
  auto pi = prefix(pat);
  int m = pat.length();
  int j = 0;
  for (char c : txt)
  {
    while (j > 0 && c != pat[j]) j = pi[j - 1];
    if (c == pat[j]) j++;
    if (j == m) return true;
  }
  return false;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  const int period = 1 << 17;
  const unsigned mask = period - 1;
  const unsigned multiplier = 1103515245u;
  const unsigned increment = 12345u;

  vector<int> lcg;

  unsigned int x = 0;
  for (int i = 0; i < period; i++)
  {
    x = x * multiplier + increment;
    lcg.push_back((x >> 16) & 1);
  }
  int test;
  cin >> test;
  while (test--)
  {
    string s;
    cin >> s;
    string txt;

    for (int i = 0; i < period + (int)s.size() - 1; i++)
    {
      txt.push_back(lcg[i & mask] + '0');
    }
    cout << (KMP(txt, s) ? "LCG\n" : "Xorshift\n");
  }
}