#include <bits/stdc++.h>
using namespace std;

int LNDS(vector<int> s)
{
    vector<int> ans;
    for (int v : s)
    {
        auto it = upper_bound(ans.begin(), ans.end(), v);
        if (it == ans.end())
        {
            ans.push_back(v);
        }
        else
        {
            *it = v;
        }
    }
    return ans.size();
}

int main()
{
    int n;
    cin >> n;
    vector<pair<int, int>> s(n);
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i].first >> a[i].second;
    }
    int v;
    cin >> v;
    for (int i = 0; i < n; i++)
    {
        s[i].first = -a[i].first + v * a[i].second;
        s[i].second = a[i].first + v * a[i].second;
    }

    sort(s.begin(), s.end());

    vector<int> arb;
    for (auto &pr : s)
    {
        // cout << pr.first << " " << pr.second << "\n";
        arb.push_back(pr.second);
    }

    vector<int> ori;
    for (auto &pr : s)
    {
        if (pr.first >= 0 && pr.second >= 0)
        {
            ori.push_back(pr.second);
        }
    }

    cout << LNDS(ori) << " ";
    cout << LNDS(arb);
}