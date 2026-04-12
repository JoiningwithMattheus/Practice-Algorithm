#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 998244353;
ll binpow(ll a, ll m) // ll
{
    ll res = 1;
    while (m)
    {
        if (m & 1)
            res = res * a % MOD;
        a = a * a % MOD;
        m >>= 1;
    }
    return res;
}

inline pair<ll, ll> compose(const pair<ll, ll> L, const pair<ll, ll> R)
{
    return {L.first * R.first % MOD, (L.first * R.second % MOD + L.second) % MOD};
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> children(n + 1);
    vector<int> parent(n + 1, 0);
    vector<ll> A(n + 1);
    for (int i = 2; i <= n; i++)
    {
        int p;
        cin >> p;
        parent[i] = p;
        children[p].push_back(i);
    }
    for (int i = 1; i <= n; i++)
    {
        cin >> A[i];
    }

    vector<int> heavy(n + 1, -1), sz(n + 1, 0), depth(n + 1, 0);
    function<void(int)> dfs_sz = [&](int v)
    {
        int best = -1;
        sz[v] = 1;
        for (int c : children[v])
        {
            depth[c] = depth[v] + 1;
            dfs_sz(c);
            sz[v] += sz[c];
            if (best == -1 || sz[c] > sz[best])
            {
                best = c;
            }
        }
        heavy[v] = best;
    };

    dfs_sz(1);

    vector<int> head(n + 1, 0), pos(n + 1, 0);
    vector<vector<int>> head_verts;
    head_verts.reserve(n);

    vector<int> head_index(n + 1, -1);
    function<void(int, int)> decom = [&](int v, int h)
    {
        head[v] = h;
        if (head_index[h] == -1)
        {
            head_index[h] = head_verts.size();
            head_verts.push_back(vector<int>());
        }
        pos[v] = head_verts[head_index[h]].size();
        head_verts[head_index[h]].push_back(v);
        if (heavy[v] != -1)
            decom(heavy[v], h);
        for (int c : children[v])
            if (c != heavy[v])
                decom(c, c);
    };

    decom(1, 1);

    int H = head_verts.size();

    vector<ll> prod_light(n + 1, 1);
    vector<int> zr_light(n + 1, 0);

    vector<ll> head_root(H, 0);
    vector<vector<pair<ll, ll>>> segs(H);
    vector<int> seg_sz(H, 0);

    auto build = [&](int hid, const vector<pair<ll, ll>> &leaves)
    {
        int m = leaves.size();
        int S = 1;
        while (S < m)
            S <<= 1;
        seg_sz[hid] = S;
        segs[hid].assign(2 * S, {1, 0});
        for (int i = 0; i < m; i++)
        {
            segs[hid][S + i] = leaves[i];
        }
        for (int i = S - 1; i >= 1; i--)
        {
            segs[hid][i] = compose(segs[hid][i << 1], segs[hid][i << 1 | 1]);
            head_root[hid] = segs[hid][1].second;
        }
    };

    auto seg_upd = [&](int hid, int ind, ll new_a, ll new_b)
    {
        int S = seg_sz[hid];
        int p = S + ind;
        if (new_a != -1)
            segs[hid][p].first = new_a;
        if (new_b != -1)
            segs[hid][p].second = new_b;
        p >>= 1;
        while (p)
        {
            segs[hid][p] = compose(segs[hid][p << 1], segs[hid][p << 1 | 1]);
            p >>= 1;
        }
        return segs[hid][1].second;
    };

    vector<int> heads;
    heads.reserve(H);

    for (auto &verts : head_verts)
    {
        heads.push_back(verts.front());
    }

    sort(heads.begin(), heads.end(), [&](int a, int b)
         { return depth[a] > depth[b]; });

    for (int h : heads)
    {
        int hid = head_index[h];
        auto &verts = head_verts[hid];
        int m = verts.size();
        vector<pair<ll, ll>> leaves;
        leaves.reserve(m);
        for (int i = 0; i < m; i++)
        {
            int v = verts[i];
            ll pr = 1;
            int z = 0;
            for (int c : children[v])
            {
                if (c == heavy[v])
                    continue;
                int ch = head_index[head[c]];
                ll pt = head_root[ch];
                if (pt == 0)
                    z++;
                else
                    pr = pr * pt % MOD;
            }
            prod_light[v] = pr;
            zr_light[v] = z;
            ll a = z ? 0 : pr;
            ll b = A[v];
            leaves.push_back({a, b});
        }
        build(hid, leaves);
    }

    while (q--)
    {
        int v;
        ll x;
        cin >> v >> x;
        A[v] = x;

        int h = head_index[head[v]];
        int ind = pos[v];
        ll old_root = head_root[h];
        ll new_root = seg_upd(h, ind, -1, x);

        head_root[h] = new_root;
        if (new_root == old_root)
        {
            cout << head_root[head_index[head[1]]] << "\n";
            continue;
        }

        int cur_head = head[v];
        ll old = old_root;
        ll cur = new_root;
        while (1)
        {
            int pv = parent[cur_head];
            if (pv == 0)
                break;

            if (old != 0)
            {
                prod_light[pv] = prod_light[pv] * binpow(old, MOD - 2) % MOD;
            }
            else
            {
                zr_light[pv]--;
            }

            if (cur != 0)
            {
                prod_light[pv] = prod_light[pv] * cur % MOD;
            }
            else
            {
                zr_light[pv]++;
            }
            int ph = head_index[head[pv]];
            int pidx = pos[pv];

            old = head_root[ph];
            cur = seg_upd(ph, pidx, zr_light[pv] ? 0 : prod_light[pv], -1);
            head_root[ph] = cur;
            if (cur == old)
            {
                break;
            }
            cur_head = head[pv];
        }
        cout << head_root[head_index[head[1]]] << "\n";
    }
}
