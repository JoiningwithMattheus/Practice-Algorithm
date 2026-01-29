#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int n;
int64 p, qcost;
vector<int64> a;
vector<vector<int>> g;
vector<int> parent_;
vector<int64> subsum;
int64 total_sum;

int dfs_subsum(int u, int p_)
{
    parent_[u] = p_;
    int64 s = a[u];
    for (int v : g[u])
        if (v != p_)
        {
            s += dfs_subsum(v, u);
        }
    subsum[u] = s;
    return (int)s;
}

int find_weighted_centroid()
{
    int best = 0;
    int64 best_val = LLONG_MAX;
    for (int u = 0; u < n; ++u)
    {
        int64 max_part = 0;
        for (int v : g[u])
        {
            if (v == parent_[u])
                continue;
            max_part = max(max_part, subsum[v]);
        }
        int64 rest = total_sum - subsum[u];
        max_part = max(max_part, rest);
        if (max_part < best_val)
        {
            best_val = max_part;
            best = u;
        }
    }
    return best;
}

int64 dfs_subsum_rooted(int u, int p_)
{
    parent_[u] = p_;
    int64 s = a[u];
    for (int v : g[u])
        if (v != p_)
        {
            s += dfs_subsum_rooted(v, u);
        }
    subsum[u] = s;
    return s;
}

int64 centers_needed;
int64 dfs_count(int u, int p, int64 m)
{
    int64 s = a[u];
    for (int v : g[u])
        if (v != p)
        {
            s += dfs_count(v, u, m);
        }
    if (s > m)
    {
        centers_needed++;
        return 0;
    }
    else
    {
        return s;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        cin >> n >> p >> qcost;
        a.assign(n, 0);
        for (int i = 0; i < n; ++i)
            cin >> a[i];
        g.assign(n, {});
        for (int i = 0; i < n - 1; ++i)
        {
            int u, v;
            cin >> u >> v;
            --u;
            --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        total_sum = 0;
        for (int i = 0; i < n; ++i)
            total_sum += a[i];
        if (total_sum == 0)
        {
            cout << 0 << '\n';
            continue;
        }

        parent_.assign(n, -1);
        subsum.assign(n, 0);
        dfs_subsum(0, -1);
        total_sum = subsum[0];

        int centroid = find_weighted_centroid();

        dfs_subsum_rooted(centroid, -1);

        vector<int64> candidates;
        candidates.push_back(0);
        {
            vector<int64> tmp = subsum;
            sort(tmp.begin(), tmp.end());
            tmp.erase(unique(tmp.begin(), tmp.end()), tmp.end());
            for (auto v : tmp)
                candidates.push_back(v);
        }
        int64 ans = LLONG_MAX;
        for (int64 m_val : candidates)
        {
            centers_needed = 0;
            int64 rem = dfs_count(centroid, -1, m_val);
            if (rem > 0)
                centers_needed++;

            if (centers_needed == 0)
                centers_needed = 1;

            int64 cost = m_val * p + centers_needed * qcost;
            if (cost < ans)
                ans = cost;
        }

        cout << ans << '\n';
    }

    return 0;
}
