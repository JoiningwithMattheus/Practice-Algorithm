#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e12 + 10;

struct Line
{
    ll m, b;
    Line(ll _m = 0, ll _b = INF) : m(_m), b(_b) {}
    inline ll eval(ll x) const
    {
        return m * x + b;
    }
};

struct Node
{
    Line ln;
    int left, right;
    Node() : ln(Line()), left(-1), right(-1) {}
    Node(Line L) : ln(L), left(-1), right(-1) {}
};

struct DLT
{
    vector<Node> nodes;
    int root;
    ll LX, RX;

    DLT(ll lx, ll rx) : LX(lx), RX(rx)
    {
        nodes.reserve(1 << 20);
        nodes.emplace_back();
        root = 0;
    }

    int newNode(const Line &L = Line())
    {
        nodes.push_back(L);
        return nodes.size() - 1;
    }

    void add_line_internal(Line nw, int v, int l, int r)
    {
        ll m = (l + r) >> 1;
        bool lef = nw.eval(l) < nodes[v].ln.eval(l);
        bool mid = nw.eval(m) < nodes[v].ln.eval(m);
        if (mid)
        {
            swap(nw, nodes[v].ln);
        }
        if (r - l == 1)
        {
            return;
        }
        else if (lef != mid)
        {
            if (nodes[v].left == -1)
                nodes[v].left = newNode();
            add_line_internal(nw, nodes[v].left, l, m);
        }
        else
        {
            if (nodes[v].right == -1)
                nodes[v].right = newNode();
            add_line_internal(nw, nodes[v].right, m, r);
        }
    }

    void add_line(Line nw)
    {
        add_line_internal(nw, root, LX, RX);
    }

    ll get_internal(ll x, int v, ll l, ll r) const
    {
        if (v == -1)
            return INF;
        ll res = nodes[v].ln.eval(x);
        if (r - l == 1)
            return res;
        ll m = (l + r) >> 1;
        if (x < m)
        {
            if (nodes[v].left == -1)
                return res;
            else
                return get_internal(x, nodes[v].left, l, m);
        }
        else
        {
            if (nodes[v].right == -1)
                return res;
            else
                return get_internal(x, nodes[v].right, m, r);
        }
    }

    ll get(ll x) const
    {
        if (x < LX)
            x = LX;
        if (x >= RX)
            x = RX - 1;
        return get_internal(x, root, LX, RX);
    }
};