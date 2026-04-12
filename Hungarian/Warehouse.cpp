#include <bits/stdc++.h>
using namespace std;

static const int INF = 1e9;

struct Point
{
  int r, c;
};

int h, w;
vector<string> grid;
vector<Point> boxes, targets;

int dr[4] = {1, -1, 0, 0};
int dc[4] = {0, 0, -1, 1};

vector<vector<int>> bfs_from(Point start)
{
  vector<vector<int>> dist(h, vector<int>(w, -1));
  queue<Point> q;
  dist[start.r][start.c] = 0;
  q.push(start);
  while (!q.empty())
  {
    auto cur = q.front();
    q.pop();

    for (int k = 0; k < 4; k++)
    {
      int nr = cur.r + dr[k];
      int nc = cur.c + dc[k];

      if (nr < 0 || nc < 0 || nr >= h || nc >= w)
      {
        continue;
      }
      if (grid[nr][nc] == '#') continue;
      if (dist[nr][nc] != -1) continue;

      dist[nr][nc] = dist[cur.r][cur.c] + 1;
      q.push({nr, nc});
    }
  }
  return dist;
}

int hungarian(const vector<vector<int>>& a)
{
  int n = a.size() - 1;
  vector<int> u(n + 1), v(n + 1), p(n + 1), way(n + 1);

  for (int i = 1; i <= n; i++)
  {
    p[0] = i;
    int j0 = 0;
    vector<int> minv(n + 1, INF);
    vector<int> used(n + 1, false);

    do
    {
      used[j0] = true;
      int i0 = p[j0];
      int delta = INF;
      int j1 = 0;

      for (int j = 1; j <= n; j++)
      {
        if (used[j]) continue;
        int cur = a[i0][j] - u[i0] - v[j];
        if (cur < minv[j])
        {
          minv[j] = cur;
          way[j] = j0;
        }
        if (minv[j] < delta)
        {
          delta = minv[j];
          j1 = j;
        }
      }

      for (int j = 0; j <= n; j++)
      {
        if (used[j])
        {
          u[p[j]] += delta;
          v[j] -= delta;
        }
        else
        {
          minv[j] -= delta;
        }
      }
      j0 = j1;
    } while (p[j0] != 0);

    do
    {
      int j1 = way[j0];
      p[j0] = p[j1];
      j0 = j1;
    } while (j0 != 0);
  }
  return -v[0];
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int test;
  cin >> test;
  while (test--)
  {
    cin >> h >> w;

    grid.resize(h);
    boxes.clear();
    targets.clear();

    for (int i = 0; i < h; i++)
    {
      cin >> grid[i];
      for (int j = 0; j < w; j++)
      {
        if (grid[i][j] == 'B')
        {
          boxes.push_back({i, j});
        }
        else if (grid[i][j] == 'X')
        {
          targets.push_back({i, j});
        }
      }
    }

    int n = boxes.size();
    if ((int)targets.size() != n)
    {
      cout << "-1\n";
      continue;
    }

    vector<vector<int>> cost(n + 1, vector<int>(n + 1, 0));

    for (int i = 0; i < n; i++)
    {
      auto dist = bfs_from(boxes[i]);
      for (int j = 0; j < n; j++)
      {
        int d = dist[targets[j].r][targets[j].c];
        cost[i + 1][j + 1] = (d == -1 ? INF : d);
      }
    }
    cout << hungarian(cost) << "\n";
  }
}
