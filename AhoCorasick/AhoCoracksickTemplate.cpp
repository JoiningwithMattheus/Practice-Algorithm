// BFS-based
#include <bits/stdc++.h>
using namespace std;
struct PST
{
    struct Node
    {
        int val;
        Node *l, *r;
        Node(int v = 0, Node *L = nullptr, Node *R = nullptr) : val(v), l(L), r(R) {}
    };
    int K;
    Node *root;

    PST(int k) : K(k)
    {
        root = new Node(0, nullptr, nullptr);
        root->l = root->r = root;
    }

    Node *build(int L, int R)
    {
        if (++L == R)
            return new Node(0, nullptr, nullptr);
        int M = (--L + R) / 2;
        return new Node(0, build(L, M), build(M, R));
    }

    int query(Node *node, int L, int R, int p)
    {
        if (++L == R)
            return node->val;
        int M = (--L + R) / 2;
        if (p < M)
        {
            return query(node->l, L, M, p);
        }
        else
        {
            return query(node->r, M, R, p);
        }
    }

    Node *update(Node *node, int L, int R, int x, int p)
    {
        if (++L == R)
            return new Node(x, root, root);
        int M = (--L + R) / 2;
        if (M > p)
        {
            return new Node(0, update(node->l, L, M, x, p), node->r);
        }
        else
        {
            return new Node(0, node->l, update(node->r, M, R, x, p));
        }
    }
};

struct AC{
    struct State{
        PST::Node *go;
        int link = 0;
        int out = 0;
    };
    PST pst;
    std::vector<State> st;
    int K;
    AC(int k) : K(k), pst(k){
        st.push_back({pst.build(0, k), 0, 0});
    }

    int new_state(PST::Node *base){
        st.push_back({base, 0, 0});
        return st.size()-1;
    }

    void add_string(const string &s){
        int v = 0;
        for(char ch : s){
            int c = ch - 'a';
            int to = pst.query(st[v].go, 0, K, c);
            if(to == 0){
                to = new_state(st[v].go);
                st[v].go = pst.update(st[v].go, 0, K, to, c);
            }
            v = to;
        }
        st[v].out++;
    }

    void build(){
        queue<int> q;
        for(int c = 0; c < K; c++){
            int nxt = pst.query(st[0].go, 0, K, c);
            if(nxt != 0){
                st[nxt].link = 0;
                q.push(nxt);
            }else{
                st[0].go = pst.update(st[0].go, 0, K, 0, c);
            }
        }

        while(!q.empty()){
            int v = q.front();
            q.pop();
            int u = st[v].link;
            for(int c = 0; c < K; c++){
                int w = pst.query(st[v].go, 0, K, c);
                if(w){
                    int go_u = pst.query(st[u].go, 0, K, c);
                    st[w].link = go_u;
                    st[w].out += st[go_u].out;
                    q.push(w);
                }else{
                    int go_u = pst.query(st[u].go, 0, K, c);
                    st[v].go = pst.update(st[v].go, 0, K, go_u, c);
                }
            }
        }
    }
};

---------------------------

const int K = 26;

struct Vertex {
    int next[K];
    bool output = false;
    int p = -1;
    char pch;
    int link = -1;
    int go[K];

    Vertex(int p=-1, char ch='$') : p(p), pch(ch) {
        fill(begin(next), end(next), -1);
        fill(begin(go), end(go), -1);
    }
};

vector<Vertex> t(1);

void add_string(string const& s) {
    int v = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (t[v].next[c] == -1) {
            t[v].next[c] = t.size();
            t.emplace_back(v, ch);
        }
        v = t[v].next[c];
    }
    t[v].output = true;
}

int go(int v, char ch);

int get_link(int v) {
    if (t[v].link == -1) {
        if (v == 0 || t[v].p == 0)
            t[v].link = 0;
        else
            t[v].link = go(get_link(t[v].p), t[v].pch);
    }
    return t[v].link;
}

int go(int v, char ch) {
    int c = ch - 'a';
    if (t[v].go[c] == -1) {
        if (t[v].next[c] != -1)
            t[v].go[c] = t[v].next[c];
        else
            t[v].go[c] = v == 0 ? 0 : go(get_link(v), ch);
    }
    return t[v].go[c];
}