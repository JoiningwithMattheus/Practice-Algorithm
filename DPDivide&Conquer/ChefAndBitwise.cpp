#include <bits/stdc++.h>
#include <climits>
using namespace std;
vector<long long> dp_cur, dp_before, a;
vector<vector<pair<long long, int>>> ors_end_at;
const int maxBit = 31;
// vector<int> cnt;
// int L = 0, R = -1;

// void add(int i)
// {
//     long long x = a[i];
//     for(int j=0; j<maxBit; j++){
//         if((x >> j) & 1LL) cnt[j]++;
//     }
// }

// void remove(int i)
// {
//     long long x = a[i];
//     for(int j=0; j<maxBit; j++){
//         if((x >> j) & 1LL) cnt[j]--;
//     }
// }

// void move(int l, int r)
// {
//     while (L < l)
//         remove(L++);
//     while (L > l)
//         add(--L);
//     while (R > r)
//         remove(R--);
//     while (R < r)
//         add(++R);
// }

// long long num()
// {
//     long long ans = 0;
//     for (int i = 0; i < maxBit; i++)
//     {
//         ans |= cnt[i] ? (1LL << i) : 0;
//     }
//     return ans;
// }

struct segTree
{
    int n;
    vector<pair<long long, int>> T;
    segTree(int _n = 0) : n(_n) {}

    void _init(int _n)
    {
        n = 1;
        while (n < _n)
            n <<= 1;
        T.assign(2 * n, {LLONG_MIN / 10, -1});
    }

    void build(const vector<long long> &arr)
    {
        int m = arr.size();
        _init(m);
        for (int i = 0; i < m; i++)
        {
            T[i + n] = {arr[i], i};
        }
        for (int i = n - 1; i >= 1; i--)
        {
            T[i] = max(T[i << 1], T[i << 1 | 1]);
        }
    }

    pair<long long, int> query(int l, int r)
    {
        if (l > r)
            return {LLONG_MIN / 10, -1};
        l += n;
        r += n;
        pair<long long, int> res = {LLONG_MIN, -1};
        while (l <= r)
        {
            if (l & 1)
                res = max(res, T[l++]);
            if (!(r & 1))
                res = max(res, T[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};
segTree tree;

void compute(int l, int r, int optl, int optr)
{
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MIN / 10, -1};

    auto &vec = ors_end_at[mid];

    int m = vec.size();

    for (int i = 0; i < m; i++)
    {
        int start = vec[i].second;

        int right = (!i ? mid : vec[i - 1].second - 1);

        int L = max(start, optl);
        int R = min(min(mid, optr), right);

        if (L > R)
            continue; // JUST SKIP

        long long orVal = vec[i].first;

        if (L == 0)
        {
            best = max(best, {orVal, 0});

            if (R >= 1)
            {
                auto q = tree.query(0, R - 1);
                best = max(best, {orVal + q.first, q.second + 1});
            }
        }
        else
        {
            auto q = tree.query(L - 1, R - 1);
            best = max(best, {orVal + q.first, q.second + 1});
        }
    }
    // move(optl, mid);
    // for (int i = optl; i <= min(mid, optr); i++)
    // {
    //     best = max(best, {(i ? dp_before[i - 1] : 0) + num(), i});
    //     remove(L++);
    // }
    dp_cur[mid] = best.first;
    compute(l, mid - 1, optl, best.second);
    compute(mid + 1, r, best.second, optr);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        // cnt.resize(maxBit, 0);
        // L = 0, R = -1;
        int n, k;
        cin >> n >> k;
        a.resize(n, 0);
        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
        }

        ors_end_at.resize(n, vector<pair<long long, int>>(0));
        vector<pair<long long, int>> prev;
        for (int i = 0; i < n; i++)
        {
            vector<pair<long long, int>> cur;
            cur.push_back({a[i], i});
            for (auto &p : prev)
            {
                long long v = p.first | a[i];
                if (cur.back().first == v)
                {
                    cur.back().second = p.second;
                }
                else
                {
                    cur.push_back({v, p.second});
                }
            }
            ors_end_at[i] = cur;
            swap(prev, cur);
        }
        dp_before.resize(n, 0);
        dp_cur.resize(n, 0);
        for (int i = 0; i < n; i++)
        {
            dp_before[i] = (i ? dp_before[i - 1] : 0) | a[i];
        }
        for (int i = 1; i < k; i++)
        {
            tree.build(dp_before);
            // cout << tree.query(1, 2).first << " ";
            compute(i, n - 1, i, n - 1);
            dp_before = dp_cur;
        }
        // for (int i = 0; i < n; i++)
        // {
        //     cout << dp_before[i] << " ";
        // }
        // cout << "\n";
        cout << dp_before[n - 1] << "\n";
    }
}