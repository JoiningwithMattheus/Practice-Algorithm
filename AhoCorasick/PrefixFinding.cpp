#include <bits/stdc++.h>
using namespace std;
using int128 = unsigned long long;
struct Node
{
    // Node *child[2];
    // int128 ans;
    // bool isprefix;
    // Node()
    // {
    //     child[0] = child[1] = nullptr;
    //     isprefix = false;
    //     ans = 0;
    // }
    vector<int> ids;
    Node *child[2];
    Node()
    {
        child[0] = child[1] = nullptr;
    }
};

int M;
vector<string> prefixes;
vector<pair<int128, int>> result;

int128 dfs(Node *node, int depth)
{
    if (!node)
    {
        return 0;
    }
    int128 total_children = 0;
    for (int i = 0; i < 2; i++)
        if (node->child[i])
            total_children += dfs(node->child[i], depth + 1);
    if (!node->ids.empty())
    {
        int shift = M - depth;
        int128 all = (int128)1 << shift;
        int128 mycount = all - total_children;
        int count = 0;
        for (int id : node->ids)
        {
            result[id].first = mycount;
            result[id].second = count++;
        }
        return all;
    }
    return total_children;
}

string int128toString(int128 x)
{
    if (x == 0)
        return "0";
    string s;
    while (x > 0)
    {
        int d = x % 10;
        s.push_back(d + '0');
        x /= 10;
    }
    return string(s.rbegin(), s.rend());
}

void freeTrie(Node *node)
{
    if (!node)
        return;
    if (node->child[0])
        freeTrie(node->child[0]);
    if (node->child[1])
        freeTrie(node->child[1]);
    delete node;
}

int main()
{
    int N;
    while (cin >> N >> M)
    {
        if (N == 0 && M == 0)
            break;
        prefixes.assign(N, "");
        result.assign(N, {0, 0});
        unordered_map<string, vector<int>> mapping;
        mapping.reserve(2 * N);
        mapping["*"].push_back(-1);
        Node *node = nullptr;
        for (int i = 0; i < N; i++)
        {
            cin >> prefixes[i];
            mapping[prefixes[i]].push_back(i);
            Node *cur = node;
            for (char c : prefixes[i])
            {
                if (c == '*')
                {
                    break;
                }
                if (!node)
                {
                    node = new Node();
                    cur = node;
                }
                int d = c - '0';
                if (!cur->child[d])
                    cur->child[d] = new Node();
                cur = cur->child[d];
            }
            if (cur)
                cur->ids.push_back(i);
        }
        dfs(node, 0);
        int128 All = (int128)1 << M;
        // cout << int128toString(All) << "\n";
        int128 used = 0;
        for (int i = 0; i < N; i++)
        {
            if (result[i].second == 0)
                used += result[i].first;
        }
        // cout << int128toString(used) << "\n";
        int128 defaultStar = All - used;
        int Q;
        cin >> Q;
        for (int q = 0; q < Q; q++)
        {
            string s;
            cin >> s;
            auto it = mapping.find(s);
            if (it != mapping.end())
            {
                if (it->second.front() == -1)
                    cout << int128toString(defaultStar) << "\n";
                else
                    cout << int128toString(result[it->second.front()].first) << "\n";
            }
            else
                cout << int128toString(defaultStar) << "\n";
        }
        cout << "\n";
        freeTrie(node);
    }
}
// #include <bits/stdc++.h>
// using namespace std;

// // print unsigned long long as decimal
// string uint128_to_string(unsigned long long x)
// {
//     if (x == 0)
//         return "0";
//     string s;
//     while (x > 0)
//     {
//         int digit = (int)(x % 10);
//         s.push_back('0' + digit);
//         x /= 10;
//     }
//     reverse(s.begin(), s.end());
//     return s;
// }

// struct Node
// {
//     int child[2];
//     bool marked;
//     // index of this node in vector (optional)
//     Node()
//     {
//         child[0] = child[1] = -1;
//         marked = false;
//     }
// };

// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     while (true)
//     {
//         int N;
//         int M;
//         if (!(cin >> N >> M))
//             return 0;
//         if (N == 0 && M == 0)
//         {
//             // termination
//             break;
//         }
//         string line;
//         vector<Node> trie;
//         trie.emplace_back(); // root index 0

//         // We'll map each inserted prefix string to the trie node index,
//         // so queries can find the node quickly.
//         // But the queries are a subset of prefixes: we can map prefix string -> node index.
//         unordered_map<string, int> prefix_to_node;
//         prefix_to_node.reserve(N * 2 + 10);

//         // The default prefix '*' MUST be considered present.
//         // Ensure that prefix "*" maps to root (0), and root is marked.
//         trie[0].marked = true;
//         prefix_to_node["*"] = 0;

//         // read N prefixes (each is up to M bits followed by '*')
//         for (int i = 0; i < N; ++i)
//         {
//             cin >> line;
//             // Normalize: ensure '*' exists at end (problem guarantees that)
//             // handle the single '*' entry as well
//             if (line == "*")
//             {
//                 trie[0].marked = true;
//                 prefix_to_node["*"] = 0;
//                 continue;
//             }
//             // Extract bit-string before '*'
//             string bits;
//             for (char c : line)
//             {
//                 if (c == '*')
//                     break;
//                 bits.push_back(c);
//             }
//             // insert bits into trie
//             int v = 0;
//             for (char c : bits)
//             {
//                 int b = (c == '1') ? 1 : 0;
//                 if (trie[v].child[b] == -1)
//                 {
//                     trie[v].child[b] = (int)trie.size();
//                     trie.emplace_back();
//                 }
//                 v = trie[v].child[b];
//             }
//             // mark node as a prefix entry
//             trie[v].marked = true;
//             // store mapping from the original prefix form (bits + '*') so queries can use same string
//             string key = bits + "*";
//             prefix_to_node[key] = v;
//         }

//         // Now read K queries
//         int K;
//         cin >> K;
//         vector<string> queries(K);
//         for (int i = 0; i < K; ++i)
//         {
//             cin >> queries[i];
//         }

//         // Precompute powers: pow2[d] = 2^d as unsigned long long
//         // We'll need 2^(M - depth) where depth in [0..M]
//         vector<unsigned long long> pow2(M + 1);
//         pow2[0] = 1;
//         for (int i = 1; i <= M; ++i)
//             pow2[i] = pow2[i - 1] * 2;

//         // We need to do a post-order traversal from root to compute:
//         // covered[v] = number of addresses in subtree that are covered by marked prefixes (descendents or self)
//         // result[v]  = number of addresses whose longest matching prefix is exactly v (only defined when v.marked)
//         int nodes = (int)trie.size();
//         vector<unsigned long long> covered(nodes, 0);
//         vector<unsigned long long> result(nodes, 0);
//         vector<int> depth(nodes, 0);

//         // compute depths by BFS/stack
//         // Because trie can be not fully binary, we'll compute depths from root:
//         {
//             queue<int> q;
//             q.push(0);
//             depth[0] = 0;
//             while (!q.empty())
//             {
//                 int v = q.front();
//                 q.pop();
//                 for (int b = 0; b <= 1; ++b)
//                 {
//                     int u = trie[v].child[b];
//                     if (u != -1)
//                     {
//                         depth[u] = depth[v] + 1;
//                         q.push(u);
//                     }
//                 }
//             }
//         }

//         // We need post-order. We'll construct an order by DFS stack.
//         vector<int> order;
//         order.reserve(nodes);
//         order.push_back(0);
//         // iterative post-order using stack
//         vector<int> stk;
//         stk.reserve(nodes);
//         stk.push_back(0);
//         vector<char> seen(nodes, 0);
//         while (!stk.empty())
//         {
//             int v = stk.back();
//             if (!seen[v])
//             {
//                 seen[v] = 1;
//                 // push children
//                 for (int b = 0; b <= 1; ++b)
//                 {
//                     int u = trie[v].child[b];
//                     if (u != -1 && !seen[u])
//                         stk.push_back(u);
//                 }
//             }
//             else
//             {
//                 stk.pop_back();
//                 order.push_back(v); // post-order append
//             }
//         }

//         // Post-order: compute covered and result
//         for (int idx = 0; idx < (int)order.size(); ++idx)
//         {
//             int v = order[idx];
//             // sum of covered children
//             unsigned long long sum_children_covered = 0;
//             for (int b = 0; b <= 1; ++b)
//             {
//                 int u = trie[v].child[b];
//                 if (u != -1)
//                     sum_children_covered += covered[u];
//             }
//             if (trie[v].marked)
//             {
//                 // whole subtree size = 2^(M - depth[v])
//                 int d = depth[v];
//                 if (d > M)
//                 {
//                     // If a prefix has length > M (shouldn't happen per statement),
//                     // then it matches 0 addresses; treat as 0.
//                     covered[v] = 0;
//                     result[v] = 0;
//                 }
//                 else
//                 {
//                     unsigned long long total_subtree = pow2[M - d];
//                     // descendant marked coverage is sum_children_covered (children covered by marked nodes)
//                     // result is what's left for this node.
//                     result[v] = total_subtree - sum_children_covered;
//                     covered[v] = total_subtree; // this node covers entire subtree
//                 }
//             }
//             else
//             {
//                 // not marked: covered is sum of children's covered
//                 covered[v] = sum_children_covered;
//                 result[v] = 0;
//             }
//         }

//         // Answer queries: map query strings to node index and print result[node]
//         for (int i = 0; i < K; ++i)
//         {
//             string q = queries[i];
//             int nodeIndex = -1;
//             if (q == "*")
//             {
//                 nodeIndex = 0;
//             }
//             else
//             {
//                 // Normalize and lookup
//                 // Remove trailing '*' if present (problem says patterns are bits followed by *)
//                 string bits;
//                 for (char c : q)
//                 {
//                     if (c == '*')
//                         break;
//                     bits.push_back(c);
//                 }
//                 string key = bits + "*";
//                 auto it = prefix_to_node.find(key);
//                 if (it != prefix_to_node.end())
//                     nodeIndex = it->second;
//                 else
//                 {
//                     // Query is guaranteed to be a subset of prefix table entries per statement.
//                     // But just in case, print 0.
//                     nodeIndex = -1;
//                 }
//             }
//             if (nodeIndex == -1)
//             {
//                 cout << "0\n";
//             }
//             else
//             {
//                 cout << uint128_to_string(result[nodeIndex]) << "\n";
//             }
//         }

//         // blank line after each test case
//         cout << "\n";
//     }
//     return 0;
// }
// PrefixLookup_Aho.cpp
// Aho-based solution for the "Prefix Lookup" problem (UVa style).
// Compile: g++ -std=c++17 -O2 PrefixLookup_Aho.cpp -o prefix_lookup
// This uses unsigned long long internally to hold counts up to 2^64.

// #include <bits/stdc++.h>
// using namespace std;

// using u128 = unsigned long long;

// // helper to print u128
// string u128_to_string(u128 x) {
//     if (x == (u128)0) return "0";
//     string s;
//     while (x > 0) {
//         int d = (int)(x % 10);
//         s.push_back('0' + d);
//         x /= 10;
//     }
//     reverse(s.begin(), s.end());
//     return s;
// }

// struct Aho {
//     struct Node {
//         int next[2];   // trie children (-1 if none)
//         int link;      // failure link
//         int go[2];     // automaton transition
//         bool marked;   // whether this node corresponds to a prefix entry
//         Node() {
//             next[0] = next[1] = -1;
//             link = -1;
//             go[0] = go[1] = -1;
//             marked = false;
//         }
//     };
//     vector<Node> nodes;
//     Aho() { nodes.emplace_back(); } // root = 0

//     int insert_bits_get_node(const string &bits) {
//         int v = 0;
//         for (char c : bits) {
//             int b = (c == '1');
//             if (nodes[v].next[b] == -1) {
//                 nodes[v].next[b] = (int)nodes.size();
//                 nodes.emplace_back();
//             }
//             v = nodes[v].next[b];
//         }
//         return v;
//     }

//     void build_automaton() {
//         queue<int> q;
//         nodes[0].link = 0;
//         // set link for direct children and go for root
//         for (int b = 0; b < 2; ++b) {
//             int u = nodes[0].next[b];
//             if (u != -1) {
//                 nodes[u].link = 0;
//                 q.push(u);
//                 nodes[0].go[b] = u;
//             } else {
//                 nodes[0].go[b] = 0;
//             }
//         }
//         // BFS
//         while (!q.empty()) {
//             int v = q.front(); q.pop();
//             for (int b = 0; b < 2; ++b) {
//                 int u = nodes[v].next[b];
//                 if (u != -1) {
//                     nodes[u].link = nodes[nodes[v].link].go[b];
//                     q.push(u);
//                 }
//                 // fill go for v (deterministic transitions)
//                 nodes[v].go[b] = (nodes[v].next[b] != -1) ? nodes[v].next[b] : nodes[nodes[v].link].go[b];
//             }
//         }
//         // ensure go for root already set; for nodes that were never visited by BFS (isolated), set go using link
//         // (above BFS sets go for visited nodes; that's enough since all reachable from root).
//     }
// };

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     while (true) {
//         int N, M;
//         if (!(cin >> N >> M)) return 0;
//         if (N == 0 && M == 0) break;

//         Aho aho;
//         // map canonical prefix string (bits + '*') to node index
//         unordered_map<string,int> map_prefix_to_node;
//         map_prefix_to_node.reserve(N * 2 + 10);

//         // default prefix "*" should be present and map to root
//         aho.nodes[0].marked = true;
//         map_prefix_to_node["*"] = 0;

//         string s;
//         for (int i = 0; i < N; ++i) {
//             cin >> s;
//             if (s == "*") {
//                 aho.nodes[0].marked = true;
//                 map_prefix_to_node["*"] = 0;
//                 continue;
//             }
//             // extract bits before '*'
//             string bits;
//             for (char c : s) {
//                 if (c == '*') break;
//                 bits.push_back(c);
//             }
//             int node = aho.insert_bits_get_node(bits);
//             aho.nodes[node].marked = true;
//             map_prefix_to_node[bits + "*"] = node;
//         }

//         int K;
//         cin >> K;
//         vector<string> queries(K);
//         for (int i = 0; i < K; ++i) cin >> queries[i];

//         // Build failure links and deterministic transitions
//         aho.build_automaton();

//         int states = (int)aho.nodes.size();

//         // Compute best[state] = index of deepest marked node reachable from state
//         // i.e., walk failure links until you find a marked node (including state itself).
//         vector<int> best(states, -1);
//         for (int v = 0; v < states; ++v) {
//             int u = v;
//             while (u != 0 && !aho.nodes[u].marked) u = aho.nodes[u].link;
//             // check u; if root is not marked (should not happen because '*' exists), we'd get -1
//             if (aho.nodes[u].marked) best[v] = u;
//             else best[v] = -1;
//         }
//         // Guarantee: root should be marked due to default prefix '*'; ensure it:
//         if (!aho.nodes[0].marked) {
//             // If judge did not give default '*' explicitly, per statement we should assume it:
//             aho.nodes[0].marked = true;
//             for (int v = 0; v < states; ++v) {
//                 if (best[v] == -1) best[v] = 0;
//             }
//         }

//         // DP over length to count number of binary strings of length M reaching each state.
//         // dp_current[state] = count for current length
//         vector<u128> dp_cur(states), dp_next(states);
//         dp_cur[0] = (u128)1;
//         for (int len = 0; len < M; ++len) {
//             fill(dp_next.begin(), dp_next.end(), (u128)0);
//             for (int v = 0; v < states; ++v) {
//                 if (dp_cur[v] == (u128)0) continue;
//                 // for bit 0 and 1
//                 int u0 = aho.nodes[v].go[0];
//                 int u1 = aho.nodes[v].go[1];
//                 dp_next[u0] += dp_cur[v];
//                 dp_next[u1] += dp_cur[v];
//             }
//             dp_cur.swap(dp_next);
//         }
//         // dp_cur now holds counts for strings of length M ending at each state
//         vector<u128> ans_for_node(states);
//         for (int v = 0; v < states; ++v) {
//             int b = best[v];
//             if (b >= 0) ans_for_node[b] += dp_cur[v];
//             // else ignore (shouldn't happen with default '*')
//         }

//         // Output answers for queries
//         for (int i = 0; i < K; ++i) {
//             string q = queries[i];
//             int nodeIndex = -1;
//             if (q == "*") nodeIndex = 0;
//             else {
//                 string bits;
//                 for (char c : q) {
//                     if (c == '*') break;
//                     bits.push_back(c);
//                 }
//                 string key = bits + "*";
//                 auto it = map_prefix_to_node.find(key);
//                 if (it != map_prefix_to_node.end()) nodeIndex = it->second;
//                 else nodeIndex = -1;
//             }
//             if (nodeIndex == -1) {
//                 cout << "0\n";
//             } else {
//                 cout << u128_to_string(ans_for_node[nodeIndex]) << "\n";
//             }
//         }
//         cout << "\n";
//     }

//     return 0;
// }
