// #include <bits/stdc++.h>
// using namespace std;

// struct Node
// {
//     int len;
//     vector<int> val;
//     Node(int l = 0) : len(l) {}
// };

// struct Fenwick
// {
//     int n;
//     vector<Node> bit;
//     Fenwick(int _n) : n(_n), bit(_n + 1) {}

//     void update(int i, Node v)
//     {
//         for (; i <= n; i += i & -i)
//         {
//             if (bit[i].len < v.len)
//             {
//                 bit[i] = v;
//             }
//             else if (bit[i].len == v.len)
//             {
//                 for (auto val : v.val)
//                 {
//                     bit[i].val.push_back(val);
//                 }
//             }
//         }
//     }

//     Node query(int i)
//     {
//         Node res;
//         for (; i > 0; i -= i & -i)
//         {
//             if (res.len < bit[i].len)
//             {
//                 res = bit[i];
//             }
//             else if (res.len == bit[i].len)
//             {
//                 for (auto val : bit[i].val)
//                 {
//                     res.val.push_back(val);
//                 }
//             }
//         }
//         return res;
//     }
// };

// int main()
// {
//     int test = 10;
//     while (test--)
//     {
//         int n;
//         cin >> n;
//         vector<int> a(n);
//         for (int i = 0; i < n; i++)
//         {
//             cin >> a[i];
//         }
//         vector<int> ac = a;
//         std::sort(ac.begin(), ac.end());
//         ac.erase(unique(ac.begin(), ac.end()), ac.end());

//         Fenwick Tree(ac.size());

//         for (int i = 0; i < n; i++)
//         {
//             int idx = lower_bound(ac.begin(), ac.end(), a[i]) - ac.begin();

//             Node q = Tree.query(idx);

//             Node cur;
//             if (q.len == 0)
//             {
//                 cur = Node(1);
//             }
//             else
//             {
//                 cur = q;
//                 cur.len++;
//             }
//             cur.val.push_back(a[i]);

//             Tree.update(idx + 1, cur);
//         }
//         Node ans = Tree.query(ac.size());
//         std::sort(ans.val.begin(), ans.val.end());
//         ans.val.erase(unique(ans.val.begin(), ans.val.end()), ans.val.end());

//         std::cout << ans.val.size() << "\n";
//         for (int i = 0; i < (int)ans.val.size(); i++)
//         {
//             std::cout << ans.val[i] << " ";
//         }
//     }
// }

#include <algorithm>
#include <bits/stdc++.h>
using namespace std;
int main()
{
    int test = 10;
    while (test--)
    {
        int n;
        cin >> n;
        vector<int> a(n), L(n), b(n), Lrev(n), R(n);
        for (auto &x : a)
        {
            cin >> x;
        }

        int Lmax = 0;

        vector<int> d;
        d.reserve(n);

        for (int i = 0; i < n; i++)
        {
            // lower_bound for strictly increasing
            auto it = lower_bound(d.begin(), d.end(), a[i]);
            int pos = it - d.begin();

            if (it == d.end())
                d.push_back(a[i]);
            else
                *it = a[i];
            L[i] = pos + 1;
        }
        Lmax = d.size();

        for (int i = 0; i < n; i++)
        {
            b[i] = -a[n - i - 1];
        }

        d.clear();
        for (int i = 0; i < n; i++)
        {
            // upperbound for non-decreasing
            auto it = lower_bound(d.begin(), d.end(), b[i]);
            int pos = it - d.begin();

            if (it == d.end())
                d.push_back(b[i]);
            else
                *it = b[i];
            Lrev[i] = pos + 1;
        }

        for (int i = 0; i < n; i++)
        {
            R[i] = Lrev[n - i - 1];
        }

        vector<int> ans;
        ans.reserve(n);

        for (int i = 0; i < n; i++)
        {
            // cout << L[i] << " " << R[i] << "\n";
            if ((L[i] + R[i] - 1) == Lmax)
            {
                ans.push_back(a[i]);
            }
        }
        sort(ans.begin(), ans.end());
        cout << ans.size() << '\n';
        for (int i = 0; i < (int)ans.size(); i++)
        {
            cout << ans[i] << " ";
        }
    }
}