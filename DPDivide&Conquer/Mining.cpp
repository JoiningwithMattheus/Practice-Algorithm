#include <bits/stdc++.h>
using namespace std;
vector<long long> dp_before, dp_cur, w, wp, a, p;

long long C(int l, int r)
{
    l++, r++;
    long long target = (w[r] - w[l - 1]) >> 1;
    int ind = r, lo = l, hi = r;
    while (lo <= hi)
    {
        int mid = (lo + hi) >> 1;
        long long medW = (w[mid] - w[l - 1]); // This should keep the original range, lo hi just used for mid!!!
        if (medW > target)
        {
            ind = mid;
            hi = mid - 1;
        }
        else
        {
            lo = mid + 1;
        }
    }
    int m = ind;
    // cout << m << " ";

    long long left = -(wp[m] - wp[l - 1]) + p[m - 1] * (w[m] - w[l - 1]); // THE LEFT SIDE IS OPPOSITE SIGN
    long long right = wp[r] - wp[m] - p[m - 1] * (w[r] - w[m]);

    return left + right;
}

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX / 10, -1};
    for (int k = optl; k <= min(optr, mid); k++)
    {
        best = min(best, {(k ? dp_before[k - 1] : 0) + C(k, mid), k});
    }
    dp_cur[mid] = best.first;
    compute(l, mid - 1, optl, best.second);
    compute(mid + 1, r, best.second, optr);
}
int main()
{
    int n, k;
    cin >> n >> k;
    w.resize(n + 1, 0);
    wp.resize(n + 1, 0);
    a.resize(n);
    p.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> p[i] >> a[i];
        w[i + 1] = w[i] + a[i];
        wp[i + 1] = wp[i] + a[i] * p[i];
        // cout << w[i + 1] << " " << wp[i + 1] << "\n";
    }
    dp_before.resize(n);
    dp_cur.resize(n);
    for (int i = 0; i < n; i++)
    {
        dp_before[i] = C(0, i);
        // cout << dp_before[i] << " ";
    }

    for (int i = 1; i < k; i++)
    {
        compute(i, n - 1, i, n - 1);
        dp_before = dp_cur;
    }
    cout << dp_before[n - 1];
}