#include <bits/stdc++.h>
using namespace std;

using ld = long double;
using cd = complex<ld>;
const int MOD = 490019;
const int PHI = MOD - 1;

void fft(vector<cd> &a, bool invert)
{
    int n = a.size();
    static vector<int> rev;
    static vector<cd> roots{{0, 0}, {1, 0}};
    if (rev.size() != (size_t)n)
    {
        int k = __builtin_ctz(n);
        rev.assign(n, 0);
        for (int i = 0; i < n; i++)
        {
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (i < rev[i])
            swap(a[i], a[rev[i]]);
    }

    if ((int)roots.size() < n)
    {
        int k = __builtin_ctz(roots.size());
        roots.resize(n);
        while ((1 << k) < n)
        {
            ld angle = acosl(-1.0L) / (1 << k);
            for (int i = 1 << (k - 1); i < (1 << k); i++)
            {
                roots[2 * i] = roots[i];
                ld ang = angle * (2 * i + 1 - (1 << k));
                roots[2 * i + 1] = cd(cosl(ang), sinl(ang));
            }
            k++;
        }
    }

    for (int len = 1; len < n; len <<= 1)
    {
        int step = len << 1;
        for (int i = 0; i < n; i += step)
        {
            for (int j = 0; j < len; j++)
            {
                cd u = a[i + j];
                cd v = a[i + j + len] * roots[len + j];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
    if (invert)
    {
        reverse(a.begin() + 1, a.end());
        for (int i = 0; i < n; i++)
        {
            a[i] /= (ld)n;
        }
    }
}

vector<long long> convolution1d(const vector<long long> &a, const vector<long long> &b)
{
    if (a.empty() || b.empty())
        return {};
    int n = 1;
    while (n < ((int)a.size() + (int)b.size() - 1))
        n <<= 1;
    vector<cd> fa(n);
    for (int i = 0; i < (int)a.size(); i++)
    {
        fa[i] = cd((ld)a[i], 0);
    }

    for (size_t i = 0; i < b.size(); ++i)
        fa[i] *= 0; // ensure capacity

    vector<cd> fb(n);
    for (int i = 0; i < (int)b.size(); i++)
    {
        fb[i] = cd((ld)b[i], 0);
    }

    fft(fa, false);
    fft(fb, false);

    for (int i = 0; i < n; i++)
    {
        fa[i] *= fb[i];
    }

    fft(fa, true);
    vector<long long> res(a.size() + b.size() - 1);
    for (int i = 0; i < (int)res.size(); i++)
    {
        res[i] = (long long)llround(fa[i].real());
    }
    return res;
}

long long modpow(long long a, long long e, long long m)
{
    long long r = 1 % m;
    while (e)
    {
        if (e & 1)
        {
            r = r * a % m;
        }
        a = a * a % m;
        e >>= 1;
    }
    return r % m;
}

long long egcd(long long a, long long b, long long &x, long long &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

long long modinv(long long a, long long m)
{
    long long x, y;
    long long g = egcd(a, m, x, y);
    if (g != 1)
        return -1;
    x = (x + m) % m;
    return x;
}

// Brute-force
int find_primitive_root(int p)
{
    vector<int> factors;
    int phi = p - 1;
    int tmp = phi;
    for (int f = 2; f * f <= tmp; f++)
    {
        if (tmp % f == 0)
        {
            factors.push_back(f);
            while (tmp % f == 0)
            {
                tmp = tmp / f;
            }
        }
    }

    if (tmp > 1)
        factors.push_back(tmp);

    for (int g = 2; g <= phi; g++)
    {
        bool ok = true;
        for (int f : factors)
        {
            if (modpow(g, phi / f, p) == 1)
            {
                ok = false;
                break;
            }
        }
        if (ok)
            return g;
    }
    return -1;
}

struct fft2d
{
    int n1, n2;
    int sz1, sz2;
    fft2d(int n1_, int n2_) : n1(n1_), n2(n2_)
    {
        sz1 = 1;
        while (sz1 < ((n1 << 1) - 1))
            sz1 <<= 1;
        sz2 = 1;
        while (sz2 < ((n2 << 1) - 1))
            sz2 <<= 1;
    }

    vector<long long> conv2d(const vector<long long> &A, const vector<long long> &B)
    {
        int S1 = sz1, S2 = sz2;

        vector<cd> FA(S1 * S2);
        vector<cd> FB(S1 * S2);
        auto idx = [&](int r, int c)
        {
            return r * S2 + c;
        };

        for (int r = 0; r < n1; r++)
        {
            for (int c = 0; c < n2; c++)
            {
                FA[idx(r, c)] = cd((ld)A[r * n2 + c], 0);
                FB[idx(r, c)] = cd((ld)B[r * n2 + c], 0);
            }
        }

        vector<cd> row(S2);
        for (int r = 0; r < S1; r++)
        {
            for (int c = 0; c < S2; c++)
            {
                row[c] = FA[idx(r, c)];
            }
            fft(row, false);
            for (int c = 0; c < S2; c++)
            {
                FA[idx(r, c)] = row[c];
            }

            for (int c = 0; c < S2; c++)
            {
                row[c] = FB[idx(r, c)];
            }
            fft(row, false);
            for (int c = 0; c < S2; c++)
            {
                FB[idx(r, c)] = row[c];
            }
        }

        vector<cd> col(S1);
        for (int c = 0; c < S2; c++)
        {
            for (int r = 0; r < S1; r++)
            {
                col[r] = FA[idx(r, c)];
            }
            fft(col, false);
            for (int r = 0; r < S1; r++)
            {
                FA[idx(r, c)] = col[r];
            }

            for (int r = 0; r < S1; r++)
            {
                col[r] = FB[idx(r, c)];
            }
            fft(col, false);
            for (int r = 0; r < S1; r++)
            {
                FB[idx(r, c)] = col[r];
            }
        }

        for (int i = 0; i < S1 * S2; i++)
        {
            FA[i] *= FB[i];
        }

        // inverse col & row
        for (int c = 0; c < S2; c++)
        {
            for (int r = 0; r < S1; r++)
            {
                col[r] = FA[idx(r, c)];
            }
            fft(col, true);
            for (int r = 0; r < S1; r++)
            {
                FA[idx(r, c)] = col[r];
            }
        }

        for (int r = 0; r < S1; r++)
        {
            for (int c = 0; c < S2; c++)
            {
                row[c] = FA[idx(r, c)];
            }
            fft(row, true);
            for (int c = 0; c < S2; c++)
            {
                FA[idx(r, c)] = row[c];
            }
        }

        int R = 2 * n1 - 1;
        int C = 2 * n2 - 1;
        vector<long long> res(R * C);
        for (int r = 0; r < R; r++)
        {
            for (int c = 0; c < C; c++)
            {
                ld val = FA[idx(r, c)].real();
                res[r * C + c] = (long long)llround(val);
            }
        }
        return res;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    long long c;
    cin >> c;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for (int i = 0; i < m; i++)
    {
        cin >> b[i];
    }

    vector<long long> powC(PHI);
    powC[0] = 1 % MOD;
    for (int e = 1; e < PHI; e++)
    {
        powC[e] = powC[e - 1] * c % MOD;
    }

    const int p1 = 491, p2 = 499;
    const int n1 = p1 - 1;
    const int n2 = p2 - 1;

    int g1 = find_primitive_root(p1);
    int g2 = find_primitive_root(p2);

    vector<int> powg1(n1), powg2(n2);
    vector<int> logg1(p1, -1), logg2(p2, -1);

    {
        int cur = 1;
        for (int e = 0; e < n1; e++)
        {
            powg1[e] = cur;
            logg1[cur] = e;
            cur = cur * g1 % p1;
        }

        cur = 1;
        for (int e = 0; e < n2; e++)
        {
            powg2[e] = cur;
            logg2[cur] = e;
            cur = cur * g2 % p2;
        }
    }

    vector<long long> A_total(n1 * n2, 0), A_odd(n1 * n2, 0), B_total(n1 * n2, 0), B_odd(n1 * n2, 0);

    vector<char> good_i(n, 0), good_j(m, 0);
    vector<long long> r491_i(n), r499_i(n), r2_i(n);
    vector<long long> s491_j(m), s499_j(m), s2_j(m);

    for (int i = 0; i < n; i++)
    {
        long long r1 = 1LL * i * i % p1;
        long long r2 = 1LL * i * i % p2;
        r2_i[i] = i & 1;
        r491_i[i] = r1;
        r499_i[i] = r2;

        if (r1 != 0 && r2 != 0)
        {
            int u1 = logg1[r1];
            int u2 = logg2[r2];
            int idx = u1 * n2 + u2;
            A_total[idx] += a[i];
            if (r2_i[i])
            {
                A_odd[idx] += a[i];
            }
            good_i[i] = 1;
        }
        else
        {
            good_i[i] = 0;
        }
    }

    for (int j = 0; j < m; j++)
    {
        long long s1 = (((1LL * j * j) % p1) * j) % p1;
        long long s2 = (((1LL * j * j) % p2) * j) % p2;
        s2_j[j] = j & 1;
        s491_j[j] = s1;
        s499_j[j] = s2;
        if (s1 != 0 && s2 != 0)
        {
            int v1 = logg1[s1];
            int v2 = logg2[s2];
            int idx = v1 * n2 + v2;
            B_total[idx] += b[j];
            if (s2_j[j])
            {
                B_odd[idx] += b[j];
            }
            good_j[j] = 1;
        }
        else
        {
            good_j[j] = 0;
        }
    }

    fft2d fft2(n1, n2);
    vector<long long> conv_total_lin = fft2.conv2d(A_total, B_total);
    vector<long long> conv_odd_lin = fft2.conv2d(A_odd, B_odd);

    vector<long long> conv_total(n1 * n2, 0), conv_odd(n1 * n2, 0);

    int R = 2 * n1 - 1, C = 2 * n2 - 1;
    for (int r = 0; r < R; r++)
    {
        for (int c = 0; c < C; c++)
        {
            int rr = r % n1;
            int cc = c % n2;
            conv_total[rr * n2 + cc] += conv_total_lin[r * C + c];
            conv_odd[rr * n2 + cc] += conv_odd_lin[r * C + c];
        }
    }

    long long m2 = PHI / 2;
    long long m491 = PHI / p1;
    long long m499 = PHI / p2;
    long long inv2 = modinv(m2 % 2, 2);
    long long inv491 = modinv(m491 % p1, p1);
    long long inv499 = modinv(m499 % p2, p2);

    long long ans = 0;

    for (int s1 = 0; s1 < n1; s1++)
    {
        for (int s2 = 0; s2 < n2; s2++)
        {
            long long tot = conv_total[s1 * n2 + s2];
            long long odd = conv_odd[s1 * n2 + s2];
            if (tot == 0)
                continue;

            long long even_pairs = tot - odd;
            long long odd_pairs = odd;

            int val491 = powg1[s1] % p1;
            int val499 = powg2[s2] % p2;

            if (even_pairs)
            {
                long long E = (val491 * m491 % PHI * inv491 % PHI + val499 * m499 % PHI * inv499) % PHI;
                ans = (ans + 1LL * (even_pairs % MOD) * powC[(int)E] % MOD) % MOD;
            }
            if (odd_pairs)
            {
                long long E = (m2 % PHI * inv2 + val491 * m491 % PHI * inv491 % PHI + val499 * m499 % PHI * inv499) % PHI;
                ans = (ans + 1LL * (odd_pairs % MOD) * powC[(int)E] % MOD) % MOD;
            }
        }
    }

    vector<int> notgood_j;
    for (int j = 0; j < m; j++)
    {
        if (!good_j[j])
        {
            notgood_j.push_back(j);
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (good_i[i])
        {
            for (int jj : notgood_j)
            {
                long long coef = 1LL * a[i] * b[jj] % MOD;
                long long e2 = (1LL * (i & 1) * (jj & 1) % 2) % 2;
                long long e491 = (1LL * r491_i[i] % p1) * s491_j[jj] % p1;
                long long e499 = (1LL * r499_i[i] % p2) * s499_j[jj] % p2;
                long long E = (e2 * m2 % PHI * inv2 + e491 * m491 % PHI * inv491 % PHI + e499 * m499 % PHI * inv499 % PHI) % PHI;
                ans += coef * powC[E] % MOD;
                ans %= MOD;
            }
        }
        else
        {
            for (int jj = 0; jj < m; jj++)
            {
                long long coef = 1LL * a[i] * b[jj] % MOD;
                long long e2 = (1LL * (i & 1) * (jj & 1) % 2) % 2;
                long long e491 = (1LL * r491_i[i] % p1) * s491_j[jj] % p1;
                long long e499 = (1LL * r499_i[i] % p2) * s499_j[jj] % p2;
                long long E = (e2 * m2 % PHI * inv2 + e491 * m491 % PHI * inv491 % PHI + e499 * m499 % PHI * inv499 % PHI) % PHI;
                ans = (ans + coef * powC[E] % MOD) % MOD;
            }
        }
    }

    ans %= MOD;
    cout << ans;
}