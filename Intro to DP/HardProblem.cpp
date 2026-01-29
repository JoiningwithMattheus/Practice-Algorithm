#include <bits/stdc++.h>
using namespace std;
int n;
vector<long long> c;
vector<vector<long long>> memo;
vector<string> s;
long long f(int i, bool r)
{
    if (i == (n - 1))
        return 0;
    if (memo[i][r] != -1)
        return memo[i][r];
    long long res = (long long)1e18; // pay atttention to sum of INT_MAX -> overflow
    string cur = s[i];
    if (r)
        reverse(cur.begin(), cur.end());
    string next = s[i + 1];
    string next_rev = string(next.rbegin(), next.rend());
    if (cur <= next)
    {
        res = min(res, f(i + 1, false));
    }
    if (cur <= next_rev)
    {
        res = min(res, c[i + 1] + f(i + 1, true));
    }
    return memo[i][r] = res;
}
int main()
{
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int energy;
        cin >> energy;
        c.push_back(energy);
    }
    for (int i = 0; i < n; i++)
    {
        string str;
        cin >> str;
        s.push_back(str);
    }
    memo.resize(n, vector<long long>(2, -1)); // avoid 0, since it can be the accurate value
    long long res = min(f(0, false), c[0] + f(0, true));
    if (res >= (long long)1e18)
    {
        cout << -1 << "\n";
    }
    else
    {
        cout << res << "\n";
    }
}
