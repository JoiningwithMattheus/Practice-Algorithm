#include <bits/stdc++.h>
using namespace std;
const int k = 26;
struct Vertex
{
    int p = -1;
    char pch;
    int link = -1;
    vector<int> out;
    vector<int> next;
    vector<int> go;
    Vertex(int parent = -1, char c = '$') : p(parent), pch(c)
    {
        next.resize(k, -1);
        go.resize(k, -1);
    }
};
vector<Vertex> t(1);

void add_string(const string &s, int id)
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
    t[v].out.push_back(id);
}

int go(int v, char ch);

int get_link(int v)
{
    if (t[v].link == -1)
    {
        if (v == 0 || t[v].p == 0)
            t[v].link = 0;
        else
            t[v].link = go(get_link(t[v].p), t[v].pch);
        if (t[v].link != 0)
            get_link(t[v].link);
        for (int c : t[t[v].link].out)
        {
            t[v].out.push_back(c);
        }
    }
    return t[v].link;
}

int go(int v, char ch)
{
    int c = ch - 'a';
    if (t[v].go[c] == -1)
    {
        if (t[v].next[c] == -1)
        {
            if (v == 0)
            {
                t[v].go[c] = 0;
            }
            else
                t[v].go[c] = go(get_link(v), ch);
        }
        else
        {
            t[v].go[c] = t[v].next[c];
        }
    }
    return t[v].go[c];
}
int main()
{
    string s;
    cin >> s;
    int q;
    cin >> q;
    vector<string> pattern(q);
    vector<int> times(q);
    for (int i = 0; i < q; i++)
    {
        cin >> times[i] >> pattern[i];
        add_string(pattern[i], i);
    }
    int v = 0;
    vector<vector<int>> ans(q);
    for (int i = 0; i < (int)s.size(); i++)
    {
        v = go(v, s[i]);
        get_link(v);
        if (!t[v].out.empty())
        {
            for (int id : t[v].out)
            {
                ans[id].push_back(i);
            }
        }
    }
    for (int i = 0; i < q; i++)
    {
        if ((int)ans[i].size() < times[i])
        {
            cout << "-1\n";
        }
        else
        {
            int len = INT_MAX;
            for (int j = 0; j < ((int)ans[i].size() - times[i] + 1); j++)
            {
                len = min(len, ans[i][j + times[i] - 1] - ans[i][j]);
            }
            cout << len + pattern[i].size() << "\n";
        }
    }
}