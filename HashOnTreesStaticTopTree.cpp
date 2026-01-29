#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 998244353;

ll binpow(ll a, ll e)
{
    ll r = 1;
    while (e)
    {
        if (e & 1)
            r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r % MOD;
}

struct Node
{
    int left = -1, right = -1;
    int parent = -1;
    int leaf = -1;
    ll a = 1, b = 0;
};

int n, q;
vector<vector<int>> children;
vector<int> parent, head, depth, sz, heavy;
vector<ll> A;

vector<Node> nodes;

int new_leaf_node(int v, ll a, ll b)
{
    Node node;
    node.left = node.right = node.parent = -1;
    node.leaf = v;
    node.a = a % MOD;
    node.b = b % MOD;
    nodes.push_back(node);
    return nodes.size() - 1;
}

int new_internal_node(int left, int right)
{
    Node node;
    node.left = left;
    node.right = right;
    node.leaf = node.parent = -1;

    ll la = nodes[left].a;
    ll lb = nodes[left].b;
    ll ra = nodes[right].a;
    ll rb = nodes[right].b;

    node.a = la * ra % MOD;
    node.b = (la * rb % MOD + lb) % MOD;

    nodes.push_back(node);
    int id = nodes.size() - 1;
    nodes[left].parent = id;
    nodes[right].parent = id;
    return id;
}

void recompute_internal(int id)
{
    int left = nodes[id].left;
    int right = nodes[id].right;

    ll la = nodes[left].a;
    ll lb = nodes[left].b;
    ll ra = nodes[right].a;
    ll rb = nodes[right].b;

    nodes[id].a = la * ra % MOD;
    nodes[id].b = (la * rb % MOD + lb) % MOD;
}

int recompute_to_root(int startid)
{
    int cur = startid;
    while (nodes[cur].parent != -1)
    {
        int p = nodes[cur].parent;
        recompute_internal(p);
        cur = p;
    }
    return cur;
}

void dfs_sz(int v)
{
    sz[v] = 1;
    int best = -1;
    for (int c : children[v])
    {
        depth[c] = depth[v] + 1;
        dfs_sz(c);
        sz[v] += sz[c];
        if (best == -1 || sz[best] < sz[c])
        {
            best = c;
        }
    }
    heavy[v] = best;
}

vector<int> head_of;

void assign_head(int v, int h)
{
    head[v] = h;
    head_of[v] = h;
    if (heavy[v] != -1)
        assign_head(heavy[v], h);
    for (int c : children[v])
    {
        if (heavy[v] != c)
        {
            assign_head(c, c);
        }
    }
}

int build_comp_tree(const vector<int> &vec, int l, int r)
{
    if (l == r)
        return vec[l];

    int mid = (l + r) >> 1;
    int L = build_comp_tree(vec, l, mid);
    int R = build_comp_tree(vec, mid + 1, r);
    int id = new_internal_node(L, R);
    return id;
}

vector<int> built_head, leaf_id, head_root;
vector<ll> prod_light;
vector<int> zr_light;

int build_path(int head_v)
{
    if (built_head[head_v])
        return head_root[head_v];

    vector<int> vec_leaves;
    int v = head_v;
    while (v != -1)
    {
        for (int c : children[v])
        {
            if (heavy[v] == c)
                continue;
            build_path(c);
        }

        ll prod = 1;
        int zr = 0;
        for (int c : children[v])
        {
            if (heavy[v] == c)
            {
                continue;
            }

            int child_head = head_of[c];
            int child_cluster = head_root[child_head];

            ll pt = nodes[child_cluster].b % MOD;
            if (pt == 0)
                zr++;
            else
                prod = prod * pt % MOD;
        }

        prod_light[v] = prod;
        zr_light[v] = zr;

        int leaf = new_leaf_node(v, zr ? 0 : prod, A[v]);
        leaf_id[v] = leaf;
        vec_leaves.push_back(leaf);

        v = heavy[v];
    }
    int root_id = build_comp_tree(vec_leaves, 0, vec_leaves.size() - 1);
    head_root[head_v] = root_id;
    built_head[head_v] = 1;
    return root_id;
}

void update_parent_light(int pv, ll old_r, ll new_r)
{
    if (old_r != 0)
    {
        prod_light[pv] = prod_light[pv] * binpow(old_r, MOD - 2) % MOD;
    }
    else
    {
        zr_light[pv]--;
    }

    if (new_r)
    {
        prod_light[pv] = prod_light[pv] * new_r % MOD;
    }
    else
    {
        zr_light[pv]++;
    }

    nodes[leaf_id[pv]].a = (zr_light[pv] ? 0 : prod_light[pv]) % MOD;
}

void handle_update(int v, ll val)
{
    A[v] = val;

    int head_v = head_of[v];
    int head_root_id = head_root[head_v];
    ll old = nodes[head_root_id].b;

    int leaf = leaf_id[v];
    nodes[leaf].b = val;

    int new_head_id = recompute_to_root(leaf);
    ll new_point = nodes[new_head_id].b;

    if (new_point == old)
        return;

    int cur = head_v;
    while (1)
    {
        int p = parent[cur];
        if (p == 0)
            return;

        update_parent_light(p, old, new_point);

        int old_root = head_root[head_of[p]];
        ll old_point = nodes[old_root].b;

        int leaf_p = leaf_id[p];
        int new_root = recompute_to_root(leaf_p);
        new_point = nodes[new_root].b;

        if (new_point == old_point)
            return;

        cur = head_of[p];
        old = old_point;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    children.assign(n + 1, {});
    parent.assign(n + 1, 0);

    for (int v = 2; v <= n; v++)
    {
        int p;
        cin >> p;
        parent[v] = p;
        children[p].push_back(v);
    }

    A.assign(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        cin >> A[i];
    }

    heavy.assign(n + 1, -1);
    head.assign(n + 1, -1);
    head_of.assign(n + 1, -1);
    sz.assign(n + 1, 0);
    depth.assign(n + 1, 0);

    dfs_sz(1);
    assign_head(1, 1);

    nodes.reserve(4 * n + 5);
    leaf_id.assign(n + 1, -1);
    head_root.assign(n + 1, -1);
    prod_light.assign(n + 1, 1);
    zr_light.assign(n + 1, 0);
    built_head.assign(n + 1, 0);

    build_path(1);

    while (q--)
    {
        int v;
        ll x;
        cin >> v >> x;
        handle_update(v, x);
        int root_cluster = head_root[head_of[1]];
        cout << nodes[root_cluster].b % MOD << "\n";
    }
}