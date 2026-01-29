// #include <bits/stdc++.h>
// #include <cstring>
// using namespace std;

// string mp(256, '0');

// void precompute()
// {
//     auto F = [&](string letters, char d)
//     {
//         for (char c : letters)
//         {
//             mp[c] = d;
//         }
//     };
//     F("abc", '2');
//     F("def", '3');
//     F("ghi", '4');
//     F("jkl", '5');
//     F("mno", '6');
//     F("pqrs", '7');
//     F("tuv", '8');
//     F("wxyz", '9');
// }

// string ToDigit(const string &s)
// {
//     string out;
//     for (char c : s)
//     {
//         out.push_back(mp[c]);
//     }
//     return out;
// }

// struct Trie
// {
//     struct Node
//     {
//         int nxt[10];
//         vector<int> out;
//         Node()
//         {
//             memset(nxt, -1, sizeof(nxt));
//         }
//     };
//     vector<Node> t;
//     Trie()
//     {
//         t.emplace_back();
//     }
//     void insert(const string &digit, int id)
//     {
//         int u = 0;
//         for (char d : digit)
//         {
//             int n = d - '0';
//             if (t[u].nxt[n] == -1)
//             {
//                 t[u].nxt[n] = t.size();
//                 t.emplace_back();
//             }
//             u = t[u].nxt[n];
//         }
//         t[u].out.push_back(id);
//     }
// } trie;

// struct Word
// {
//     string s, d;
// };
// vector<Word> dict;
// vector<vector<int>> groups;
// int main()
// {
//     int N;
//     precompute();
//     while (cin >> N)
//     {
//         if (N == 0)
//             break;
//         dict.resize(N);
//         for (int i = 0; i < N; i++)
//         {
//             cin >> dict[i].s;
//             dict[i].d = ToDigit(dict[i].s);
//         }

//         trie = Trie();
//         for (int i = 0; i < N; i++)
//         {
//             trie.insert(dict[i].d, i);
//         }

//         int Q;
//         cin >> Q;
//         for (int q = 0; q < Q; q++)
//         {
//             string s;
//             cin >> s;
//             int n = s.length();
//             string digits;
//             for (char c : s)
//             {
//                 digits.push_back(ToDigit(string{c}).back());
//             }

//             vector<long long> dp(n + 1, INT_MAX);
//             vector<long long> bestLen(n + 1), bestId(n + 1), bestMove(n + 1), bestIsD(n + 1);

//             dp[n] = 0;
//             for (int i = n - 1; i >= 0; i--)
//             {
//                 int u = 0;
//                 for (int step = 0; (i + step) < n; step++)
//                 {
//                     int d = digits[i + step] - '0';
//                     if (trie.t[u].nxt[d] == -1)
//                         break;
//                     u = trie.t[u].nxt[d];
//                     if (trie.t[u].out.empty())
//                         continue;
//                     auto &cand = trie.t[u].out;
//                     int t = cand.size();
//                     for (int k = 0; k < t; k++)
//                     {
//                         int id = cand[k];
//                         int len = step + 1;
//                         if (memcmp(dict[id].s.data(), s.data() + i, len) != 0)
//                             continue;
//                         int cycle = min(k, t - k);
//                         int cost = len + cycle + ((i + len) < n ? 1 : 0) + dp[i + len];
//                         if (cost < dp[i])
//                         {
//                             bestLen[i] = len;
//                             bestId[i] = id;
//                             bestMove[i] = cycle;
//                             bestIsD[i] = (cycle == 0 ? 0 : (k > (t - k)));
//                             dp[i] = cost;
//                         }
//                     }
//                 }
//             }
//             string out;
//             int i = 0;
//             while (i < n)
//             {
//                 int len = bestLen[i];
//                 int id = bestId[i];
//                 int cycle = bestMove[i];
//                 int move = bestIsD[i];
//                 out += dict[id].d;
//                 if (cycle)
//                 {
//                     if (move)
//                         out += "D(" + to_string(cycle) + ")";
//                     else
//                         out += "U(" + to_string(cycle) + ")";
//                 }
//                 if (i + len < n)
//                     out += "R";
//                 i += len;
//             }
//             cout << out << "\n";
//         }
//     }
// }

#include <bits/stdc++.h>
using namespace std;
string mp(256, '0');

void precompute()
{
    auto F = [&](string letters, char d)
    {
        for (char c : letters)
        {
            mp[c] = d;
        };
    };
    F("abc", '2');
    F("def", '3');
    F("ghi", '4');
    F("jkl", '5');
    F("mno", '6');
    F("pqrs", '7');
    F("tuv", '8');
    F("wxyz", '9');
}

string ToDigits(const string s)
{
    string out;
    for (char c : s)
    {
        out.push_back(mp[c]);
    }
    return out;
}

struct Trie
{
    struct Node
    {
        int nxt[10];
        vector<int> out;
        Node()
        {
            memset(nxt, -1, sizeof(nxt));
        }
    };
    vector<Node> t;
    Trie()
    {
        t.emplace_back();
    }
    void insert(const string s, int id)
    {
        int u = 0;
        for (char c : s)
        {
            int d = c - '0';
            if (t[u].nxt[d] == -1)
            {
                t[u].nxt[d] = t.size();
                t.emplace_back();
            }
            u = t[u].nxt[d];
        }
        t[u].out.push_back(id);
    }
};

struct Word
{
    string s, d;
};

vector<Word> dict;
int main()
{
    int N, Q;
    precompute();
    while (cin >> N)
    {
        if (N == 0)
            break;
        dict.resize(N);
        auto trie = Trie();
        for (int i = 0; i < N; i++)
        {
            cin >> dict[i].s;
            dict[i].d = ToDigits(dict[i].s);
            trie.insert(dict[i].d, i);
        }
        cin >> Q;
        while (Q--)
        {
            string T;
            cin >> T;
            int L = T.length();

            string digits;

            for (char c : T)
            {
                digits.push_back(ToDigits(string{c}).back());
            }

            vector<long long> dp(L + 1, INT_MAX / 10);
            vector<long long> bestLen(L + 1), bestId(L + 1), bestMove(L + 1), isD(L + 1);
            dp[L] = 0;
            for (int i = L - 1; i >= 0; i--)
            {
                int u = 0;
                for (int step = 0; (step + i) < L; step++)
                {
                    int d = digits[i + step] - '0'; // keep checking the later character
                    if (trie.t[u].nxt[d] == -1)
                        break;
                    u = trie.t[u].nxt[d];
                    if (trie.t[u].out.empty())
                        continue;
                    auto &cand = trie.t[u].out; // faster for &
                    int t = cand.size();
                    for (int k = 0; k < t; k++)
                    {
                        int id = cand[k];
                        int len = step + 1;
                        if (memcmp(dict[id].s.data(), T.data() + i, len) != 0)
                            continue;
                        int cycle = min(k, t - k);
                        int cost = len + cycle + (i + len < L ? 1 : 0) + dp[i + len];
                        if (cost < dp[i])
                        {
                            bestId[i] = id;
                            bestLen[i] = len;
                            bestMove[i] = cycle;
                            isD[i] = (cycle == 0 ? 0 : (k > (t - k)));
                            dp[i] = cost;
                        }
                    }
                }
            }
            int i = 0;
            string out;
            while (i < L)
            {
                int id = bestId[i];
                int move = bestMove[i];
                bool D = isD[i];
                int len = bestLen[i];
                out += dict[id].d;
                if (move)
                {
                    if (D)
                    {
                        out += "D(" + to_string(move) + ")";
                    }
                    else
                    {
                        out += "U(" + to_string(move) + ")";
                    }
                }
                if (i + len < L)
                {
                    out += "R";
                }
                i += len;
            }
            cout << out << "\n";
        }
    }
}

/*
1
echo
1
echoecho
4
on
m
n
o
2
mono
moon
0
*/