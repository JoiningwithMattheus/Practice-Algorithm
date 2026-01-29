#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<long long> dp_cur, dp_before, arr;
vector<int> cntbit(32, 0);
// int WS = 0;
// int L = 0, R = -1;

// ll curAns = 0;

// void remove(int i)
// {
//     ll x = arr[i];
//     for (int i = 30; i >= 0; i--)
//     {
//         if ((x >> i) & 1)
//         {
//             curAns -= (1LL << i) * (1LL * (WS - cntbit[i]));
//             cntbit[i]--;
//         }
//         else if (cntbit[i])
//         {
//             curAns -= (1LL << i) * 1LL * cntbit[i];
//         }
//     }
//     WS--;
// }

// void add(int i)
// {
//     ll x = arr[i];
//     WS++;
//     for (int i = 30; i >= 0; i--)
//     {
//         if ((x >> i) & 1)
//         {
//             cntbit[i]++;
//             curAns += (1LL << i) * (1LL * (WS - cntbit[i]));
//         }
//         else if (cntbit[i])
//         {
//             curAns += (1LL << i) * 1LL * cntbit[i];
//         }
//     }
// }

// void move(int l, int r)
// {
//     if (l > r)
//         return;
//     while (L < l)
//         remove(L++);
//     while (L > l)
//         add(--L);
//     while (R > r)
//         remove(R--);
//     while (R < r)
//         add(++R);
// }
int n, m;

size_t tri_index(ll l, ll r)
{
    return (size_t)(l * 1LL * n - l * (l - 1) / 2 + (r - l));
}

vector<ll> cost;

void precompute()
{
    for (int l = 0; l < n; l++)
    {
        fill(cntbit.begin(), cntbit.end(), 0);
        ll cur = 0;
        int len = 0;
        for (int r = l; r < n; r++)
        {
            ll x = arr[r];
            for (int i = 0; i < 31; i++)
            {
                if (x & (1 << i))
                {
                    cur += (1LL << i) * 1LL * (len - cntbit[i]);
                    cntbit[i]++;
                }
                else
                {
                    cur += (1LL << i) * 1LL * cntbit[i];
                }
            }
            len++;
            cost[tri_index(l, r)] = cur;
        }
    }
}

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX, -1};
    // move(optl, mid);
    for (int i = optl; i <= min(mid, optr); i++)
    {
        best = min(best, {(i ? dp_before[i - 1] : 0) + cost[tri_index(i, mid)], i});
        // remove(L++);
    }
    // std::cout << "best " << mid << " " << best.first << "\n";
    dp_cur[mid] = best.first;
    compute(l, mid - 1, optl, best.second);
    compute(mid + 1, r, best.second, optr);
}
int main()
{
    cin >> n >> m;
    m++;
    arr.assign(n, 0);
    dp_cur.assign(n, 0);
    dp_before.assign(n, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cost.assign(n * (n + 1) / 2 + 1, 0);

    precompute();

    for (int i = 0; i < n; i++)
    {
        // add(++R);
        dp_before[i] = cost[tri_index(0, i)];
        // cout << dp_before[i] << " ";
    }
    // move(0, 2);
    // cout << curAns << " ";

    // move(3, 5);
    // cout << curAns << " ";

    for (int i = 1; i < m; i++)
    {
        compute(i, n - 1, i, n - 1);
        dp_before = dp_cur;
    }
    // for (int i = 0; i < n; i++)
    // {
    //     std::cout << dp_before[i] << "\n";
    // }
    cout << dp_before[n - 1];
}