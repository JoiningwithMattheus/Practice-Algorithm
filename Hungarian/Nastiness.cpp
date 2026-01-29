#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct segtree
{
    static int n;
    vector<int> s;
    segtree(int n_ = 0) : s(4 * n_, INF)
    {
        n = n_;
    }

    void build(vector<int> &a, int l = 0, int r = n, int v = 0)
    {
        if (l + 1 == r)
        {
            s[v] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(a, l, mid, 2 * v + 1);
        build(a, mid, r, 2 * v + 2);
    }

    void update(int pos, int x, int l = 0, int r = n, int v = 0)
    {
        if (l + 1 == pos)
        {
            s[v] = x;
            return;
        }
    }
}

int
main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}