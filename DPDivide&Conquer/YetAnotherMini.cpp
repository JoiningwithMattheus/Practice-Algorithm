#include <bits/stdc++.h>
#include <climits>
using namespace std;

vector<long long> dp_cur, dp_before;
vector<long long> cnt, val;
long long curAns = 0;
int L = 0, R = -1;

void remove(int i)
{
    int x = val[i];
    curAns -= (cnt[x] * (cnt[x] - 1)) >> 1;
    if (--cnt[x] >= 2)
    {
        curAns += (cnt[x] * (cnt[x] - 1)) >> 1;
    }
}

void add(int i)
{
    int x = val[i];
    if (cnt[x] >= 2)
        curAns -= (cnt[x] * (cnt[x] - 1)) >> 1;
    cnt[x]++;
    curAns += (cnt[x] * (cnt[x] - 1)) >> 1;
}

void move(int l, int r)
{
    while (L > l)
        add(--L);
    while (L < l)
        remove(L++);
    while (R > r)
        remove(R--);
    while (R < r)
        add(++R);
}

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX, -1};
    move(optl, mid);
    for (int k = optl; k <= min(mid, optr); k++)
    {
        best = min(best, {(k ? dp_before[k - 1] : 0) + curAns, k});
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
    val.resize(n);
    dp_before.resize(n);
    dp_cur.resize(n);
    cnt.resize(n+1, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> val[i];
    }
    for(int i=0; i<n; i++){
        add(++R);
        dp_before[i] = curAns;
    }
    for(int i=1; i<k; i++){
        compute(0, n-1, 0, n-1);
        dp_before = dp_cur;
    }
    cout << dp_before[n-1];
}