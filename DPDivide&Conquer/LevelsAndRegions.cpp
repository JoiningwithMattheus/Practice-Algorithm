#include <bits/stdc++.h>
using namespace std;

vector<double> A, B, pref, dp_cur, dp_before;

double C(int l, int r)
{
    if (r == l)
        return 1;
    return (r - l + 1) + (A[r + 1] - A[l]) - pref[l] * (B[r + 1] - B[l]);
}

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<double, int> best = {LLONG_MAX/10, -1}; // PAY ATTENTION TO DOUBLE
    for (int k = optl; k <= min(mid, optr); k++)
    {
        best = min(best, {(k ? dp_before[k - 1] : 0) + C(k, mid), k});
    }
    dp_cur[mid] = best.first;
    int opt = best.second;
    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}

int main()
{
    int n, k;
    cin >> n >> k;
    vector<double> val(n);
    for (int i = 0; i < n; i++)
    {
        cin >> val[i];
    }
    pref.resize(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        pref[i] = pref[i - 1] + val[i - 1];
    }
    A.resize(n + 1, 0);
    A[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        A[i] = A[i - 1] + pref[i - 1] / val[i - 1];
        // cout << A[i] << "\n";
    }
    B.resize(n + 1, 0);
    B[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        B[i] = B[i - 1] + 1 / val[i - 1];
    }
    dp_cur.resize(n);
    dp_before.resize(n);
    for (int i = 0; i < n; i++)
    {
        dp_before[i] = C(0, i);
    }
    for (int i = 1; i < k; i++)
    {
        compute(0, n - 1, 0, n - 1);
        dp_before = dp_cur;
        // for(int i=0; i<n; i++){
        //     cout << dp_before[i] << " ";
        // }
    }
    cout << dp_before[n - 1];
    // cout << C(1, 3);
}