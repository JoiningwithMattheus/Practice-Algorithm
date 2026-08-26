#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MOD = 1000000007, N = 1000005;

struct P { ll x, y; };
P A, B, T;
vector<P> ban;
vector<int> fact(N), invf(N);

ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
bool zero(P p) { return p.x == 0 && p.y == 0; }

int pw(int a, int e) {
  ll r = 1;
  while (e) {
    if (e & 1) r = r * a % MOD;
    a = 1LL * a * a % MOD;
    e >>= 1;
  }
  return r;
}

int C(int n, int k) {
  if (n < 0 || k < 0 || k > n || n >= N) return 0;
  return 1LL * fact[n] * invf[k] % MOD * invf[n - k] % MOD;
}

P norm(P p) {
  ll g = gcd(abs(p.x), abs(p.y));
  return {p.x / g, p.y / g};
}

bool coef(P p, P d, ll& t) {
  if (zero(d)) return t = 0, zero(p);
  if (cross(p, d)) return false;
  if (d.x) {
    if (p.x % d.x) return false;
    t = p.x / d.x;
  } else {
    if (p.y % d.y) return false;
    t = p.y / d.y;
  }
  return true;
}

bool clear_path(ll t, ll s, const set<ll>& bad) {
  if (t == 0) return true;
  if (s == 0 || t % s) return false;
  ll cnt = t / s;
  if (cnt < 0) return false;
  for (ll i = 1; i <= cnt; ++i)
    if (bad.count(i * s)) return false;
  return true;
}

int mono(ll t, vector<ll> s, set<ll> bad) {
  if (s[0] < 0) {
    t = -t;
    for (ll& x : s) x = -x;
    set<ll> nb;
    for (ll x : bad) nb.insert(-x);
    bad.swap(nb);
  }
  if (t < 0) return 0;

  vector<int> dp(t + 1);
  dp[0] = 1;
  for (int i = 1; i <= t; ++i) {
    if (bad.count(i)) continue;
    for (ll x : s) if (i >= x) {
      dp[i] += dp[i - x];
      if (dp[i] >= MOD) dp[i] -= MOD;
    }
  }
  return dp[t];
}

int opposite(ll t, ll a, ll b, const set<ll>& bad0) {
  ll p = max(a, b), q = -min(a, b), g = gcd(p, q);
  if (t % g) return 0;
  t /= g, p /= g, q /= g;

  set<ll> bad;
  ll mx = abs(t);
  for (ll x : bad0) if (x % g == 0) {
    bad.insert(x / g);
    mx = max(mx, abs(x / g));
  }

  int L = mx + 2 * p * q + p + q + 2000, O = L, M = 2 * L + 1;
  auto in = [&](ll x) { return -L <= x && x <= L; };
  auto id = [&](ll x) { return int(x + O); };

  vector<char> dead(M), from0(M), tot(M), ok(M);
  vector<int> deg(M), ways(M);
  for (ll x : bad) if (in(x)) dead[id(x)] = 1;

  auto bfs = [&](ll st, ll d1, ll d2, vector<char>& vis) {
    if (!in(st) || dead[id(st)]) return;
    queue<int> q;
    vis[id(st)] = 1, q.push(id(st));
    while (!q.empty()) {
      int u = q.front(); q.pop();
      ll x = u - O;
      for (ll d : {d1, d2}) {
        ll y = x + d;
        if (!in(y)) continue;
        int v = id(y);
        if (!dead[v] && !vis[v]) vis[v] = 1, q.push(v);
      }
    }
  };

  bfs(0, p, -q, from0);
  bfs(t, -p, q, tot);
  if (!from0[id(t)]) return 0;

  int need = 0;
  for (int i = 0; i < M; ++i) if ((ok[i] = from0[i] && tot[i])) {
    ++need;
    ll x = i - O;
    for (ll d : {p, -q})
      if (in(x + d) && from0[id(x + d)] && tot[id(x + d)]) ++deg[id(x + d)];
  }

  queue<int> qv;
  for (int i = 0; i < M; ++i) if (ok[i] && !deg[i]) qv.push(i);
  ways[id(0)] = 1;

  int done = 0;
  while (!qv.empty()) {
    int u = qv.front(); qv.pop(); ++done;
    ll x = u - O;
    for (ll d : {p, -q}) {
      ll y = x + d;
      if (!in(y) || !ok[id(y)]) continue;
      int v = id(y);
      ways[v] += ways[u];
      if (ways[v] >= MOD) ways[v] -= MOD;
      if (--deg[v] == 0) qv.push(v);
    }
  }
  return done == need ? ways[id(t)] : -1;
}

int solve1D() {
  if (zero(A) && zero(B)) return zero(T) ? -1 : 0;

  P d = zero(A) ? norm(B) : norm(A);
  ll t, a, b;
  if (!coef(T, d, t)) return 0;
  coef(A, d, a), coef(B, d, b);

  set<ll> bad;
  for (P p : ban) {
    ll x;
    if (coef(p, d, x)) bad.insert(x);
  }

  vector<ll> s = {a, b};
  sort(s.begin(), s.end());
  s.erase(unique(s.begin(), s.end()), s.end());

  if (s.size() == 1) {
    if (s[0] == 0) return t == 0 ? -1 : 0;
    return clear_path(t, s[0], bad);
  }

  if (s[0] == 0 || s[1] == 0)
    return clear_path(t, s[0] ? s[0] : s[1], bad) ? -1 : 0;

  if ((s[0] < 0) == (s[1] < 0)) return mono(t, s, bad);
  return opposite(t, s[0], s[1], bad);
}

bool lattice(P p, pair<int, int>& r) {
  ll D = cross(A, B), x = cross(p, B), y = cross(A, p);
  if (x % D || y % D) return false;
  x /= D, y /= D;
  if (x < 0 || y < 0) return false;
  r = {int(x), int(y)};
  return true;
}

int solve2D() {
  pair<int, int> tar;
  if (!lattice(T, tar)) return 0;

  vector<pair<int, int>> v = {tar};
  for (P p : ban) {
    pair<int, int> q;
    if (lattice(p, q) && q.first <= tar.first && q.second <= tar.second) v.push_back(q);
  }

  sort(v.begin(), v.end(), [](auto a, auto b) {
    return a.first + a.second == b.first + b.second ? a < b
                                                    : a.first + a.second < b.first + b.second;
  });
  v.erase(unique(v.begin(), v.end()), v.end());

  vector<int> dp(v.size());
  for (int i = 0; i < (int)v.size(); ++i) {
    auto [x, y] = v[i];
    dp[i] = C(x + y, x);
    for (int j = 0; j < i; ++j) {
      auto [a, b] = v[j];
      if (a <= x && b <= y)
        dp[i] = (dp[i] - 1LL * dp[j] * C(x - a + y - b, x - a) % MOD + MOD) % MOD;
    }
  }
  return dp.back();
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  fact[0] = 1;
  for (int i = 1; i < N; ++i) fact[i] = 1LL * fact[i - 1] * i % MOD;
  invf[N - 1] = pw(fact[N - 1], MOD - 2);
  for (int i = N - 1; i; --i) invf[i - 1] = 1LL * invf[i] * i % MOD;

  int tc, k;
  cin >> tc;
  while (tc--) {
    cin >> T.x >> T.y >> k >> A.x >> A.y >> B.x >> B.y;
    ban.resize(k);
    for (P& p : ban) cin >> p.x >> p.y;
    cout << (cross(A, B) ? solve2D() : solve1D()) << '\n';
  }
}
