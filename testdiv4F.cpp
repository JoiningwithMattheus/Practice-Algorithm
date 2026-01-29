#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        int q;
        cin >> n >> q;
        int N = 1 << n;
        vector<uint> a(N + 1);
        for (int i = 1; i <= N; ++i)
            cin >> a[i];

        int base = 1 << n;
        int SZ = base << 1;
        vector<uint> seg(SZ, 0);
        vector<int> sz(SZ, 0);

        for (int i = 0; i < N; ++i)
        {
            seg[base + i] = a[i + 1];
            sz[base + i] = 1;
        }

        for (int node = base - 1; node >= 1; --node)
        {
            seg[node] = seg[node << 1] ^ seg[(node << 1) | 1];
            sz[node] = sz[node << 1] + sz[(node << 1) | 1];
        }

        while (q--)
        {
            int b;
            uint c;
            cin >> b >> c;
            uint delta = a[b] ^ c;
            int node = base + (b - 1);
            int above = 0;
            while (node > 1)
            {
                int parent = node >> 1;
                int left = parent << 1;
                int right = left | 1;
                if (node == left)
                {
                    uint left_xor_prime = seg[left] ^ delta;
                    uint right_xor = seg[right];
                    bool left_wins = (left_xor_prime >= right_xor);
                    if (!left_wins)
                    {
                        above += sz[right];
                    }
                }
                else
                {
                    uint left_xor = seg[left];
                    uint right_xor_prime = seg[right] ^ delta;
                    bool left_wins = (left_xor >= right_xor_prime);
                    if (left_wins)
                    {
                        above += sz[left];
                    }
                }
                node = parent;
            }
            cout << above << '\n';
        }
    }
    return 0;
}
