#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct Node
{
    int len;
    int cnt;
    Node(int l = 0, int c = 0) : len(l), cnt(c) {}
};

Node merge(const Node &a, const Node &b)
{
    if (a.len > b.len)
        return a;
    if (b.len > a.len)
        return b;
    return Node(a.len, (a.cnt + b.cnt) % MOD);
}

struct Fenwick
{
    int n;
    vector<Node> bit;
    Fenwick(int _n = 0) : n(_n), bit(n + 1) {}

    void update(int i, Node v)
    {
        for (; i <= n; i += i & -i)
        {
            if (v.len > bit[i].len)
            {
                bit[i] = v;
            }
            else if (bit[i].len == v.len)
            {
                bit[i].cnt += v.cnt;
                bit[i].cnt %= MOD;
            }
        }
    }

    Node query(int i)
    {
        Node res;
        for (; i > 0; i -= i & -i)
        {
            res = merge(res, bit[i]);
        }
        return res;
    }
};

int main()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a)
    {
        cin >> x;
    }
    vector<int> ac = a;
    sort(ac.begin(), ac.end());
    ac.erase(unique(ac.begin(), ac.end()), ac.end());

    Fenwick Tree(ac.size());

    for (int i = 0; i < n; i++)
    {
        int idx = lower_bound(ac.begin(), ac.end(), a[i]) - ac.begin();
        Node q = Tree.query(idx);

        Node cur;
        if (q.len == 0)
        {
            cur = Node(1, 1);
        }
        else
        {
            cur = Node(q.len + 1, q.cnt);
        }

        Tree.update(idx + 1, cur);
    }

    Node ans = Tree.query(ac.size());
    cout << ans.len << " " << ans.cnt % MOD;
}