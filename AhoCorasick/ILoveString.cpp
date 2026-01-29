// BFS-based
#include <bits/stdc++.h>
using namespace std;

int toNum(char c)
{
    if (c < 'a')
    {
        return (c - 'A') + 26;
    }
    return c - 'a';
}
const int k = 52;

struct Vertex
{
    vector<int> next;
    int p = -1;
    vector<int> out;
    char pch;
    int link = -1;
    vector<int> go;
    Vertex(int p = -1, char c = '$') : p(p), pch(c)
    {
        next.resize(k, -1);
        go.resize(k, -1);
    }
};

vector<Vertex> t;

void add_string(const string &s, int id)
{
    int v = 0;
    for (char ch : s)
    {
        int c = toNum(ch);
        if (t[v].next[c] == -1)
        {
            t[v].next[c] = t.size();
            t.emplace_back(v, ch);
        }
        v = t[v].next[c];
    }
    t[v].out.emplace_back(id);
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
    int c = toNum(ch);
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
    int test;
    cin >> test;
    while (test--)
    {
        t.resize(1);
        string s;
        cin >> s;
        int q;
        cin >> q;
        vector<int> ans(q, 0);
        string pattern;
        for (int i = 0; i < q; i++)
        {
            cin >> pattern;
            add_string(pattern, i);
        }
        int v = 0;
        for (char ch : s)
        {
            v = go(v, ch);
            if (!t[v].out.empty())
            {
                for (int id : t[v].out)
                {
                    ans[id] = 1;
                }
            }
            int u = v;
            while (u != 0)
            {
                if (!t[u].out.empty())
                {
                    for (int id : t[u].out)
                    {
                        ans[id] = 1;
                    }
                }
                u = get_link(u);
            }
        }
        for(int i=0; i<q; i++){
            if(ans[i] == 1){
                cout << "y\n";
            }else{
                cout << "n\n";
            }
        }
        t.clear();
    }
}