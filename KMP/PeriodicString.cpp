#include <bits/stdc++.h>
using namespace std;
vector<int> pref(string s)
{
  int n = s.length();
  vector<int> pi(n, 0);
  for (int i = 1; i < n; i++)
  {
    int j = pi[i - 1];
    while (j > 0 && (s[j] != s[i])) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}
int main()
{
  int test;
  cin >> test;
  for (int tc = 0; tc < test; tc++)
  {
    string s;
    cin >> s;
    auto pi = pref(s);
    int n = s.length();
    int period = n - pi[n - 1];
    if (n % period != 0) period = n;
    cout << period << "\n";
    if (tc + 1 < test) cout << "\n";
  }
}
