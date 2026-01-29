#include <bits/stdc++.h>
#include <climits>
using namespace std;
vector<long long> dp_cur, dp_before, val;
vector<int> cnt;
long long cur_ans = 0;
int L = 0, R = -1;
void add(int i)
{
    int x = val[i];
    if (cnt[x] == 0)
        cur_ans++;
    cnt[x]++;
}
void remove(int i)
{
    int x = val[i];
    cnt[x]--;
    if (cnt[x] == 0)
        cur_ans--;
}
void move(int l, int r)
{
    while (L < l)
        remove(L++);
    while (L > l)
        add(--L);
    while (R < r)
        add(++R);
    while (R > r)
        remove(R--);
}
void compute(int l, int r, int optl, int optr)
{
    if (l > r)
    {
        return;
    }
    int mid = (l + r) >> 1;
    pair<long long, int> best = {-1, -1};
    move(optl, mid);
    for (int k = optl; k <= min(optr, mid); k++)
    {
        best = max(best, {(k ? dp_before[k - 1] : 0) + cur_ans, k});
        remove(L++);
    }
    dp_cur[mid] = best.first;
    compute(l, mid - 1, optl, best.second);
    compute(mid + 1, r, best.second, optr);
}
int main()
{
    int n, k;
    cin >> n >> k;
    dp_before.resize(n);
    dp_cur.resize(n);
    cnt.resize(n + 1, 0); // because ai <= n
    val.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> val[i];
        add(++R);
        dp_before[i] = cur_ans;
        // cout << dp_before[i];
    }
    for (int i = 1; i < k; i++)
    {
        compute(i, n - 1, i, n - 1);
        dp_before = dp_cur;
    }
    cout << dp_before[n - 1];
}