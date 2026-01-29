import sys
sys.setrecursionlimit(1 << 25)

def solve():
    input = sys.stdin.readline
    t = int(input())
    for _ in range(t):
        n = int(input())
        adj = [[] for _ in range(n)]
        for _e in range(n-1):
            u,v = map(int, input().split())
            u -= 1; v -= 1
            adj[u].append(v); adj[v].append(u)

        # build parent and an explicit postorder
        parent = [-1]*n
        parent[0] = -2
        stack = [0]
        order = []
        while stack:
            u = stack.pop()
            order.append(u)
            for v in adj[u]:
                if parent[v] == -1:
                    parent[v] = u
                    stack.append(v)
        # order is a preorder; we will process reversed(order) for postorder
        dp = [[False]*3 for _ in range(n)]

        for u in reversed(order):
            children = [v for v in adj[u] if parent[v] == u]
            if not children:
                # leaf
                dp[u][1] = True
                continue

            dpson = [True, False, False]  # zero shakes so far
            for v in children:
                new = [False, False, False]
                for i in range(3):
                    if not dp[v][i]:
                        continue
                    for j in range(3):
                        if not dpson[j]:
                            continue
                        new[(i + j) % 3] = True
                dpson = new

            # case u not shaken:
            dp[u][0] |= dpson[0]
            dp[u][1] |= dpson[1]
            dp[u][2] |= dpson[2]
            # case u shaken (no descendants shaken): exactly 1 shake
            dp[u][1] = True

        print("YES" if dp[0][0] else "NO")

if __name__ == "__main__":
    solve()
