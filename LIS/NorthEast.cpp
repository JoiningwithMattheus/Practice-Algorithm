#include <bits/stdc++.h>
using namespace std;
struct Point
{
    int x, y, ind;
};

struct Fenwick
{
    int n;
    vector<int> bit;
    Fenwick(int _n = 0) : n(_n) { bit.assign(n + 1, 0); }
    void update(int i, int val)
    {
        for (; i <= n; i += i & -i)
            bit[i] = max(bit[i], val);
    }
    int query(int i)
    {
        int ans = 0;
        for (; i > 0; i -= i & -i)
            ans = max(ans, bit[i]);
        return ans;
    }
    void reset()
    {
        fill(bit.begin(), bit.end(), 0);
    }
};
int main()
{
    int n;
    cin >> n;
    vector<Point> pts(n);
    for (int i = 0; i < n; i++)
    {
        cin >> pts[i].x >> pts[i].y;
        pts[i].ind = i + 1;
    }
    vector<int> ys(n);
    for (int i = 0; i < n; i++)
    {
        ys[i] = pts[i].y;
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = ys.size();
    for (int i = 0; i < n; i++)
    {
        pts[i].y = lower_bound(ys.begin(), ys.end(), pts[i].y) - ys.begin() + 1;
    }
    vector<int> L(n + 1, 0), R(n + 1, 0);
    sort(pts.begin(), pts.end(), [](const Point a, const Point b)
         {
        if(a.x != b.x)return a.x < b.x;
        return a.y < b.y; });
    Fenwick Tree(m);

    for (int i = 0; i < n;)
    {
        int j = i;
        while (j < n && pts[j].x == pts[i].x)
            j++;
        for (int t = i; t < j; t++)
        {
            L[pts[t].ind] = Tree.query(pts[t].y - 1) + 1;
        }
        for (int t = i; t < j; t++)
        {
            Tree.update(pts[t].y, L[pts[t].ind]); // store the length after updating
        }
        i = j;
    }

    sort(pts.begin(), pts.end(), [](Point a, Point b)
         {
        if(a.x != b.x){
            return a.x > b.x;
        }
        return a.y < b.y; });

    int Lmax = *max_element(L.begin(), L.end());

    for (int i = 0; i < n; i++)
        pts[i].y = m - pts[i].y + 1;

    Tree.reset();

    for (int i = 0; i < n;)
    {
        int j = i;
        while (j < n && pts[i].x == pts[j].x)
            j++;
        for (int t = i; t < j; t++)
        {
            R[pts[t].ind] = Tree.query(pts[t].y - 1) + 1;
        }
        for (int t = i; t < j; t++)
        {
            Tree.update(pts[t].y, R[pts[t].ind]);
        }
        i = j;
    }

    vector<int> A, B;
    vector<int> cnt(Lmax + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        if (L[i] + R[i] - 1 == Lmax)
        {
            A.push_back(i);
            cnt[L[i]]++;
        }
    }

    for (int ind : A)
    {
        if (cnt[L[ind]] == 1)
        {
            B.push_back(ind);
        }
    }

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    cout << A.size() << " ";
    for (int i = 0; i < (int)A.size(); i++)
    {
        cout << A[i] << " ";
    }
    cout << "\n";
    cout << B.size() << " ";
    for (int ind : B)
    {
        cout << ind << " ";
    }
}