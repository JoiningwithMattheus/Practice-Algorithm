#include <bits/stdc++.h>
using namespace std;

// using uint64t = unsigned long long;
const int k = 26;
// const int maxn = 2e3 + 10;

// vector<uint64t> powAB(maxn, 1);

// void preprocessPowAB()
// {
//     for (int i = 0; i < (maxn - 1); i++)
//     {
//         powAB[i + 1] = powAB[i] * BASE;
//     }
// }

struct Vertex
{
    int p = -1;
    int link = -1;
    char pch;
    bool done = false;
    vector<int> go;
    vector<int> next;
    vector<long long> suff;
    Vertex(int p = -1, char c = '$') : p(p), pch(c)
    {
        go.assign(k, -1);
        next.assign(k, -1);
        suff.assign(k + 1, 0);
    }
};
vector<Vertex> t;

void add_string(const string &s, long long w)
{
    int v = 0;
    for (char ch : s)
    {
        int c = ch - 'a';
        if (t[v].next[c] == -1)
        {
            t[v].next[c] = t.size();
            t.emplace_back(v, ch);
        }
        v = t[v].next[c];
    }
    for (int i = 0; i < (int)s.length(); i++)
    {
        t[v].suff[i] += w;
    }
}

int go(int v, char ch);

int get_link(int v)
{
    if (t[v].link == -1)
    {
        if (v == 0 || t[v].p == 0)
        {
            t[v].link = 0;
        }
        else
        {
            t[v].link = go(get_link(t[v].p), t[v].pch);
        }
    }
    return t[v].link;
}

int go(int v, char ch)
{
    int c = ch - 'a';
    if (t[v].go[c] == -1)
    {
        if (t[v].next[c] != -1)
        {
            t[v].go[c] = t[v].next[c];
        }
        else
        {
            if (v == 0)
            {
                t[v].go[c] = 0;
            }
            else
            {
                t[v].go[c] = go(get_link(v), ch);
            }
        }
    }
    return t[v].go[c];
}

void dfs(int v)
{
    if (t[v].done)
        return;
    int to = t[v].link;
    dfs(to);
    for (int i = 0; i < k; i++)
    {
        t[v].suff[i] += t[to].suff[i];
    }
    t[v].done = true;
}

// inline uint64t getHash(const vector<uint64t> &X, int L, int R)
// {
//     return X[R + 1] - X[L] * powAB[R - L + 1];
// }

// inline uint64t stringHash(const string &s)
// {
//     uint64t h = 0;
//     for (char c : s)
//     {
//         h = h * BASE + (uint64t)(c + 1);
//     }
//     return h;
// }

int main()
{
    int test;
    cin >> test;
    // preprocessPowAB();
    while (test--)
    {
        t.clear();
        t.resize(1);
        string a, b;
        cin >> a >> b;
        int n1 = a.size();
        int n2 = b.size();
        int q;
        cin >> q;
        vector<pair<string, int>> pattern(q);
        for (int i = 0; i < q; i++)
        {
            cin >> pattern[i].first >> pattern[i].second;
            add_string(pattern[i].first, pattern[i].second);
        }

        for (int v = 0; v < (int)t.size(); v++)
        {
            get_link(v);
            for (int i = 0; i < k; i++)
            {
                go(v, i + 'a');
            }
        }

        t[0].done = true;
        for (int v = 0; v < (int)t.size(); v++)
        {
            if (t[v].done)
            {
                continue;
            }
            dfs(v);
        }

        int v = 0;

        vector<long long> preA(n1), sufb(n2);
        for (int i = 0; i < n1; i++)
        {
            v = go(v, a[i]);
            preA[i] = t[v].suff[0];
        }
        for (int i = 1; i < n1; i++)
        {
            preA[i] += preA[i - 1];
        }

        v = 0;
        for (int i = 0; i < n2; i++)
        {
            v = go(v, b[i]);
            for (int j = min(i, k - 1); j >= 0; j--)
            {
                sufb[i - j] += t[v].suff[j] - t[v].suff[j + 1];
            }
        }

        for (int i = n2 - 2; i >= 0; i--)
        {
            sufb[i] += sufb[i + 1];
        }

        long long ans = 0;
        v = 0;
        for (int pa = 0; pa < n1; pa++)
        {
            v = go(v, a[pa]);
            for (int sb = 0; sb < n2; sb++)
            {
                int u = v;
                long long cur = preA[pa] + sufb[sb];
                for (int i = sb; i < min(n2, k + sb); i++)
                {
                    u = go(u, b[i]);
                    cur += t[u].suff[i - sb + 1];
                }
                ans = max(ans, cur);
            }
        }
        cout << ans << "\n";

        // vector<uint64t> prefA(n1 + 1, 0), prefB(n2 + 1, 0);
        // unordered_map<uint64t, long long> maxA, maxB;
        // for (int i = 0; i < n1; i++)
        // {
        //     prefA[i + 1] = prefA[i] * BASE + (uint64t)(a[i] + 1);
        // }
        // for (int i = 0; i < n2; i++)
        // {
        //     prefB[i + 1] = prefB[i] * BASE + (uint64t)(b[i] + 1);
        // }

        // maxA.reserve(2 * n1 * k + 10);
        // maxB.reserve(2 * n2 * k + 10);
        // maxA[0] = 0;
        // maxB[0] = 0;

        // vector<long long> bestA_state(t.size(), INT_MIN / 10);
        // long long bestA_all = 0, bestB_all = 0;

        // for (int i = 0; i < n1; i++)
        // {
        //     long long cur = 0;
        //     int v = 0;
        //     for (int j = i; j < n1; j++)
        //     {
        //         v = go(v, a[j]);
        //         get_link(v);
        //         int L = j - i + 1;
        //         cur += t[v].output;
        //         if (v > (int)bestA_state.size())
        //         {
        //             bestA_state.resize(v + 1, INT_MIN / 10);
        //         }
        //         bestA_state[v] = max(bestA_state[v], cur);
        //         bestA_all = max(bestA_all, cur);

        //         for (int index = 1; index <= min(L, k); index++)
        //         {
        //             uint64t key = getHash(prefA, j - index + 1, j);
        //             maxA[key] = max(maxA[key], cur);
        //         }
        //     }
        // }

        // for (int i = 0; i < n2; i++)
        // {
        //     long long cur = 0;
        //     int v = 0;
        //     for (int j = i; j < n2; j++)
        //     {
        //         v = go(v, b[j]);
        //         get_link(v);
        //         int L = j - i + 1;
        //         cur += t[v].output;
        //         bestB_all = max(bestB_all, cur);

        //         for (int index = 1; index <= min(L, k); index++)
        //         {
        //             uint64t key = getHash(prefB, i, i + index - 1);
        //             maxB[key] = max(maxB[key], cur);
        //         }
        //     }
        // }

        // vector<long long> bestB_from(bestA_state.size(), INT_MIN / 10);

        // for (int u = 0; u < (int)bestA_state.size(); u++)
        // {
        //     if (bestA_state[u] < 0)
        //         continue;
        //     for (int i = 0; i < n2; ++i)
        //     {
        //         int s = u;
        //         long long cur = 0;
        //         for (int j = i; j < n2; j++)
        //         {
        //             s = go(s, b[j]);
        //             get_link(s);
        //             cur += t[s].output;
        //             bestB_from[u] = max(bestB_from[u], cur);
        //         }
        //     }
        // }

        // long long ans = bestA_all + bestB_all;
        // for (int u = 0; u < (int)bestA_state.size(); u++)
        // {
        //     if (bestA_state[u] < 0)
        //         continue;
        //     long long left = bestA_state[u];
        //     long long right = bestB_from[u];
        //     ans = max(ans, left + right);
        // }
        // unordered_map<uint64t, unordered_map<uint64t, long long>> cross;
        // cross.reserve(2 * k * q + 10);

        // for (auto &pt : pattern)
        // {
        //     const string &s = pt.first;
        //     long long w = 0;
        //     int v = 0;
        //     for (int i = 0; i < (int)s.size(); i++)
        //     {
        //         v = go(v, s[i]);
        //         get_link(v);
        //         w += t[v].output;
        //     }
        //     for (int i = 1; i < (int)s.size(); i++)
        //     {
        //         uint64t Lh = stringHash(s.substr(0, i));
        //         uint64t Rh = stringHash(s.substr(i));
        //         cross[Lh][Rh] = w;
        //     }
        // }

        // long long ans = bestA_all + bestB_all;
        // for (auto &key1 : cross)
        // {
        //     uint64t Lh = key1.first;
        //     auto itA = maxA.find(Lh);
        //     if (itA == maxA.end())
        //     {
        //         continue;
        //     }
        //     for (auto &key2 : key1.second)
        //     {
        //         uint64t Rh = key2.first;
        //         long long val = key2.second;
        //         auto itB = maxB.find(Rh);
        //         if (itB == maxB.end())
        //         {
        //             continue;
        //         }
        //         ans = max(ans, itA->second + itB->second + val);
        //     }
        // }
        // cout << ans << "\n";
    }
}
/*
1
aaaaba
abbaaab
3
aa 1
babb 10
ababb 100
*/