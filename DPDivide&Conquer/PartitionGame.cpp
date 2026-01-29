#include <bits/stdc++.h>
using namespace std;
vector<long long> dp_cur, dp_before, a;
vector<deque<int>> window;
long long cur_ans = 0;
int L = 0, R = -1;
void remove(int i, bool l)
{
    int x = a[i];
    if (window[x].size() == 1)
    {
        window[x].pop_back();
    }
    else
    {
        cur_ans -= (window[x].back() - window[x].front());
        if (l)
            window[x].pop_front();
        else
            window[x].pop_back();
        if(window[x].size() >= 2){ // Remove but still add the remainings!!!
            cur_ans += window[x].back() - window[x].front();
        }
    }
}
void add(int i, bool l)
{
    int x = a[i];
    if (!window[x].empty())
        cur_ans -= window[x].back() - window[x].front();
    if (l)
        window[x].push_front(i);
    else
        window[x].push_back(i);
    cur_ans += window[x].back() - window[x].front();
}
void move(int l, int r)
{
    while (L < l)
        remove(L++, 1);
    while (L > l)
        add(--L, 1);
    while (R < r)
        add(++R, 0);
    while (R > r)
        remove(R--, 0);
}
void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX, -1};
    move(optl, mid);
    for (int k = optl; k <= min(optr, mid); k++)
    {
        best = min(best, {(k ? dp_before[k - 1] : 0) + cur_ans, k});
        remove(L++, 1);
    }
    dp_cur[mid] = best.first;
    compute(l, mid - 1, optl, best.second);
    compute(mid + 1, r, best.second, optr);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    dp_cur.resize(n);
    dp_before.resize(n);
    a.resize(n);
    window.resize(n + 1);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++)
    {
        add(++R, 0);
        dp_before[i] = cur_ans;
    }
    for (int i = 1; i < k; i++)
    {
        compute(0, n - 1, 0, n - 1);
        dp_before = dp_cur;
    }
    // for (int i = 0; i < n; i++)
    // {
    //     cout << dp_before[i] << " ";
    // }
    cout << dp_before[n-1];
}