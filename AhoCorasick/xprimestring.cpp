#include <bits/stdc++.h>
using namespace std;
const int k = 9;
struct Vertex
{
    int p;
    int link = -1;
    char pch;
    bool output = false;
    vector<int> next;
    vector<int> go;
    Vertex(int p = -1, char c = '$') : p(p), pch(c)
    {
        next.resize(k, -1);
        go.resize(k, -1);
        output = false;
    }
};

vector<Vertex> t(1);

void add_string(const string &s)
{
    int v = 0;
    for (char ch : s)
    {
        int c = ch - '1';
        if (t[v].next[c] == -1)
        {
            t[v].next[c] = t.size();
            t.emplace_back(v, ch);
        }
        v = t[v].next[c];
    }
    t[v].output = true;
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
    t[v].output |= t[t[v].link].output;
    return t[v].link;
}

vector<string> createPattern(int x)
{
    vector<string> res;
    string cur;
    function<void(int)> dfs = [&](int sum)
    {
        if (x == sum)
        {
            int n = cur.size();
            vector<int> pref(n + 1, 0);
            for (int i = 0; i < n; i++)
                pref[i + 1] = pref[i] + (cur[i] - '0');
            bool ok = true;
            for (int l = 0; l < n && ok; l++)
            {
                for (int r = l; r < n; r++)
                {
                    int len = r - l + 1;
                    if (len == n)
                        continue;
                    int subsum = pref[r + 1] - pref[l];
                    if (subsum > 0 && (x % subsum == 0))
                    {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok)
                res.push_back(cur);
            return;
        }
        for (int d = 1; d <= 9; d++)
        {
            if (sum + d > x)
                break;
            cur.push_back(d + '0');
            dfs(d + sum);
            cur.pop_back();
        }
    };
    dfs(0);
    return res;
}

int go(int v, char ch)
{
    int c = ch - '1';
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

int main()
{
    string s;
    cin >> s;
    int x;
    cin >> x;
    vector<string> pat = createPattern(x);
    for (int i = 0; i < (int)pat.size(); i++)
    {
    //    cout << pat[i] << "\n";
        add_string(pat[i]);
    }
    int size = t.size();
    vector<int> dp(size, INT_MAX / 10), ndp(size, INT_MAX / 10);
    dp[0] = 0;
    for (int i = 0; i < (int)s.size(); i++)
    {
        fill(ndp.begin(), ndp.end(), INT_MAX / 10);
        for (int v = 0; v < size; v++)
        {
            if (dp[v] == INT_MAX / 10)
                continue;

            ndp[v] = min(ndp[v], dp[v] + 1);

            int to = go(v, s[i]);
            if (!t[to].output)
            {
                ndp[to] = min(ndp[to], dp[v]);
            }
        }
        dp = ndp;
    }
    int ans = *min_element(dp.begin(), dp.end());
    cout << ans;
}
