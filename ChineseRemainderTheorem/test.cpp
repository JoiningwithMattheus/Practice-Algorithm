#include <bits/stdc++.h>
using namespace std;

using ld = long double;
using cd = complex<ld>;
const int MOD = 490019;
const int PHI = MOD - 1; // 490018 = 2 * 491 * 499

// ---------- FFT (iterative Cooley-Tukey) ----------
void fft(vector<cd> &a, bool invert)
{
    int n = (int)a.size();
    static vector<int> rev;
    static vector<cd> roots{{0, 0}, {1, 0}};
    if ((int)rev.size() != n)
    {
        int k = __builtin_ctz(n);
        rev.assign(n, 0);
        for (int i = 0; i < n; i++)
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
    }
    for (int i = 0; i < n; i++)
        if (i < rev[i])
            swap(a[i], a[rev[i]]);
    if ((int)roots.size() < n)
    {
        int k = __builtin_ctz(roots.size());
        roots.resize(n);
        while ((1 << k) < n)
        {
            ld angle = acosl(-1.0L) / (1 << k);
            for (int i = 1 << (k - 1); i < (1 << k); ++i)
            {
                roots[2 * i] = roots[i];
                ld ang = angle * (2 * i + 1 - (1 << k));
                roots[2 * i + 1] = cd(cosl(ang), sinl(ang));
            }
            ++k;
        }
    }
    for (int len = 1; len < n; len <<= 1)
    {
        int step = len << 1;
        for (int i = 0; i < n; i += step)
        {
            for (int j = 0; j < len; ++j)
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
            a[i] /= (ld)n;
    }
}

// 1D convolution wrapper (not used directly but kept for testing)
vector<long long> convolution1d(const vector<long long> &a, const vector<long long> &b)
{
    if (a.empty() || b.empty())
        return {};
    int n = 1;
    while (n < (int)a.size() + (int)b.size() - 1)
        n <<= 1;
    vector<cd> fa(n);
    for (size_t i = 0; i < a.size(); ++i)
        fa[i] = cd((ld)a[i], 0);
    for (size_t i = 0; i < b.size(); ++i)
        fa[i] *= 0; // ensure capacity
    vector<cd> fb(n);
    for (size_t i = 0; i < b.size(); ++i)
        fb[i] = cd((ld)b[i], 0);
    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++)
        fa[i] *= fb[i];
    fft(fa, true);
    vector<long long> res(a.size() + b.size() - 1);
    for (size_t i = 0; i < res.size(); ++i)
        res[i] = (long long)llround(fa[i].real());
    return res;
}

// ---------- Helpers ----------
long long modpow(long long a, long long e, long long m)
{
    long long r = 1 % m;
    a %= m;
    while (e)
    {
        if (e & 1)
            r = (__int128)r * a % m;
        a = (__int128)a * a % m;
        e >>= 1;
    }
    return r;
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
    y = x1 - (a / b) * y1;
    return g;
}

long long inv_mod(long long a, long long m)
{
    long long x, y;
    long long g = egcd(a, m, x, y);
    if (g != 1)
        return -1;
    x %= m;
    if (x < 0)
        x += m;
    return x;
}

// Build discrete log map and pow table for prime p (primitive root found by brute-force)
int find_primitive_root(int p)
{
    // p prime small (~500), brute-force
    vector<int> factors;
    int phi = p - 1;
    int tmp = phi;
    for (int f = 2; f * f <= tmp; ++f)
        if (tmp % f == 0)
        {
            factors.push_back(f);
            while (tmp % f == 0)
                tmp /= f;
        }
    if (tmp > 1)
        factors.push_back(tmp);
    for (int g = 2; g < p; ++g)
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

// 2D FFT-based convolution: input arrays of size n1 x n2, output linear convolution of size (2*n1-1) x (2*n2-1)
struct FFT2D
{
    int n1, n2;
    int sz1, sz2;
    FFT2D(int n1_, int n2_) : n1(n1_), n2(n2_)
    {
        sz1 = 1;
        while (sz1 < 2 * n1 - 1)
            sz1 <<= 1;
        sz2 = 1;
        while (sz2 < 2 * n2 - 1)
            sz2 <<= 1;
    }
    // a and b are flattened row-major arrays of size n1*n2
    // returns linear conv in a vector of size (2*n1-1) * (2*n2-1) flattened row-major
    vector<long long> conv2d(const vector<long long> &A, const vector<long long> &B)
    {
        int S1 = sz1, S2 = sz2;
        // allocate arrays as a single vector of complex numbers
        vector<cd> FA(S1 * S2);
        vector<cd> FB(S1 * S2);
        auto idx = [&](int r, int c)
        { return r * S2 + c; };

        // copy into padded arrays (top-left corner)
        for (int r = 0; r < n1; r++)
        {
            for (int c = 0; c < n2; c++)
            {
                FA[idx(r, c)] = cd((ld)A[r * n2 + c], 0);
                FB[idx(r, c)] = cd((ld)B[r * n2 + c], 0);
            }
        }

        // FFT rows
        vector<cd> row(S2);
        for (int r = 0; r < S1; r++)
        {
            // copy row r
            for (int c = 0; c < S2; c++)
                row[c] = FA[idx(r, c)];
            fft(row, false);
            for (int c = 0; c < S2; c++)
                FA[idx(r, c)] = row[c];

            for (int c = 0; c < S2; c++)
                row[c] = FB[idx(r, c)];
            fft(row, false);
            for (int c = 0; c < S2; c++)
                FB[idx(r, c)] = row[c];
        }

        // FFT columns
        vector<cd> col(S1);
        for (int c = 0; c < S2; c++)
        {
            for (int r = 0; r < S1; r++)
                col[r] = FA[idx(r, c)];
            fft(col, false);
            for (int r = 0; r < S1; r++)
                FA[idx(r, c)] = col[r];

            for (int r = 0; r < S1; r++)
                col[r] = FB[idx(r, c)];
            fft(col, false);
            for (int r = 0; r < S1; r++)
                FB[idx(r, c)] = col[r];
        }

        // pointwise multiply
        for (int i = 0; i < S1 * S2; i++)
            FA[i] *= FB[i];

        // inverse FFT columns
        for (int c = 0; c < S2; c++)
        {
            for (int r = 0; r < S1; r++)
                col[r] = FA[idx(r, c)];
            fft(col, true);
            for (int r = 0; r < S1; r++)
                FA[idx(r, c)] = col[r];
        }
        // inverse FFT rows
        for (int r = 0; r < S1; r++)
        {
            for (int c = 0; c < S2; c++)
                row[c] = FA[idx(r, c)];
            fft(row, true);
            for (int c = 0; c < S2; c++)
                FA[idx(r, c)] = row[c];
        }

        // Now FA holds the linear convolution results in top-left (2*n1-1) x (2*n2-1).
        int R = 2 * n1 - 1;
        int C = 2 * n2 - 1;
        vector<long long> res(R * C);
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
            {
                ld val = FA[idx(r, c)].real();
                long long rounded = (long long)llround(val);
                res[r * C + c] = rounded;
            }
        return res;
    }
};

// ---------- Main solution ----------
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long c;
    if (!(cin >> n >> m >> c))
        return 0;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int j = 0; j < m; j++)
        cin >> b[j];

    // Precompute c^e for e=0..PHI-1
    vector<int> powC(PHI);
    powC[0] = 1 % MOD;
    for (int e = 1; e < PHI; e++)
        powC[e] = (int)((1LL * powC[e - 1] * (c % MOD)) % MOD);

    // primes used
    const int p1 = 491, p2 = 499;
    const int n1 = p1 - 1; // 490
    const int n2 = p2 - 1; // 498

    // find primitive roots
    int g1 = find_primitive_root(p1);
    int g2 = find_primitive_root(p2);
    // pow and log tables
    vector<int> powg1(n1), powg2(n2);
    vector<int> logg1(p1, -1), logg2(p2, -1);
    {
        int cur = 1;
        for (int e = 0; e < n1; e++)
        {
            powg1[e] = cur;
            logg1[cur] = e;
            cur = (int)((1LL * cur * g1) % p1);
        }
        cur = 1;
        for (int e = 0; e < n2; e++)
        {
            powg2[e] = cur;
            logg2[cur] = e;
            cur = (int)((1LL * cur * g2) % p2);
        }
    }

    // K mod components (we may need K = 1 since exponent multiplies i^2*j^3 directly, but
    // general code keeps form Kmodp if needed)
    long long K = 1 % PHI; // in problem statement we have exponent = i^2 * j^3; so K=1
    int K2 = K % 2;
    int Kp1 = (int)(K % p1);
    int Kp2 = (int)(K % p2);

    // Build A_total, A_odd, B_total, B_odd for indices with both residues nonzero.
    vector<long long> A_total(n1 * n2, 0), A_odd(n1 * n2, 0);
    vector<long long> B_total(n1 * n2, 0), B_odd(n1 * n2, 0);

    vector<char> good_i(n, 0), good_j(m, 0);
    vector<int> r491_i(n), r499_i(n), r2_i(n);
    vector<int> s491_j(m), s499_j(m), s2_j(m);

    // Precompute residues for i
    for (int i = 0; i < n; i++)
    {
        int r1 = (int)((1LL * i * i) % p1);
        int r2v = (int)((1LL * i * i) % p2);
        int r2mod = i & 1;
        r491_i[i] = r1;
        r499_i[i] = r2v;
        r2_i[i] = r2mod;
        if (r1 != 0 && r2v != 0)
        {
            int u1 = logg1[r1]; // in 0..n1-1
            int u2 = logg2[r2v];
            int idx = u1 * n2 + u2;
            A_total[idx] += a[i];
            if (r2mod)
                A_odd[idx] += a[i];
            good_i[i] = 1;
        }
        else
        {
            good_i[i] = 0;
        }
    }
    // Precompute residues for j
    for (int j = 0; j < m; j++)
    {
        int s1 = (int)((1LL * j * j % p1) * j % p1);  // j^3 % p1
        int s2v = (int)((1LL * j * j % p2) * j % p2); // j^3 % p2
        int s2mod = j & 1;
        s491_j[j] = s1;
        s499_j[j] = s2v;
        s2_j[j] = s2mod;
        if (s1 != 0 && s2v != 0)
        {
            int v1 = logg1[s1];
            int v2 = logg2[s2v];
            int idx = v1 * n2 + v2;
            B_total[idx] += b[j];
            if (s2mod)
                B_odd[idx] += b[j];
            good_j[j] = 1;
        }
        else
        {
            good_j[j] = 0;
        }
    }

    // 2D convolution using FFT
    FFT2D fft2(n1, n2);
    vector<long long> conv_total_lin = fft2.conv2d(A_total, B_total); // size (2*n1-1)*(2*n2-1)
    vector<long long> conv_odd_lin = fft2.conv2d(A_odd, B_odd);

    // fold linear convolution into cyclic size n1 x n2
    vector<long long> conv_total(n1 * n2, 0), conv_odd(n1 * n2, 0);
    int R = 2 * n1 - 1, C = 2 * n2 - 1;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
        {
            int rr = r % n1;
            int cc = c % n2;
            conv_total[rr * n2 + cc] += conv_total_lin[r * C + c];
            conv_odd[rr * n2 + cc] += conv_odd_lin[r * C + c];
        }

    // Precompute CRT multipliers to combine residues (t2 mod2, r491 mod491, r499 mod499) -> E mod PHI
    // PHI = 2 * 491 * 499
    long long m2 = PHI / 2;                // 245009
    long long m491 = PHI / p1;             // 998
    long long m499 = PHI / p2;             // 982
    long long inv_m2 = inv_mod(m2 % 2, 2); // usually 1
    long long inv_m491 = inv_mod(m491 % p1, p1);
    long long inv_m499 = inv_mod(m499 % p2, p2);
    // Combine: E = (t2 * m2 * inv_m2 + e491 * m491 * inv_m491 + e499 * m499 * inv_m499) % PHI

    // Now assemble answer. We will handle the pairs counted by the convolutions (both residues nonzero)
    long long ans = 0;
    auto add_mod = [&](long long v)
    { ans += v; if (ans >= (1LL<<62)) ans %= MOD; };

    for (int s1 = 0; s1 < n1; ++s1)
    {
        for (int s2 = 0; s2 < n2; ++s2)
        {
            long long tot = conv_total[s1 * n2 + s2];
            long long odd = conv_odd[s1 * n2 + s2];
            if (tot == 0)
                continue;
            long long even_pairs = tot - odd; // parity product = 0
            long long odd_pairs = odd;        // parity product = 1

            // compute numeric residues e491 and e499 for this (s1,s2)
            int val491 = powg1[s1]; // = g1^s1 mod p1 => equals r*s % p1 for nonzero residues
            int val499 = powg2[s2]; // = g2^s2 mod p2

            int e491_num = (int)((1LL * Kp1 * val491) % p1);
            int e499_num = (int)((1LL * Kp2 * val499) % p2);

            // parity product 0 => t2 = 0 (regardless of K2) because (i%2)*(j%2)=0
            if (even_pairs)
            {
                int t2 = 0;
                long long E = (((long long)t2 * m2 % PHI) * inv_m2 % PHI + ((long long)e491_num * m491 % PHI) * inv_m491 % PHI + ((long long)e499_num * m499 % PHI) * inv_m499 % PHI) % PHI;
                // add even_pairs * c^E
                add_mod((1LL * (even_pairs % MOD) * powC[(int)E]) % MOD);
            }
            // parity product 1 => t2 = K2 * 1 (if K2==1 then t2=1 else 0)
            if (odd_pairs)
            {
                int t2 = (K2 == 1) ? 1 : 0;
                long long E = (((long long)t2 * m2 % PHI) * inv_m2 % PHI + ((long long)e491_num * m491 % PHI) * inv_m491 % PHI + ((long long)e499_num * m499 % PHI) * inv_m499 % PHI) % PHI;
                add_mod((1LL * (odd_pairs % MOD) * powC[(int)E]) % MOD);
            }
        }
    }

    // Now handle the pairs NOT included in convolution: i or j had zero residue in p1 or p2.
    // We'll loop over all i; if i is good, only pair with j not_good; if i not good, pair with all j.
    // That covers exactly all remaining pairs.
    vector<int> notgood_j;
    for (int j = 0; j < m; j++)
        if (!good_j[j])
            notgood_j.push_back(j);

    for (int i = 0; i < n; i++)
    {
        if (good_i[i])
        {
            // pair with j not good
            for (int jj : notgood_j)
            {
                long long coef = 1LL * a[i] * b[jj] % MOD;
                // compute E components numerically:
                int e2 = (int)((1LL * (i & 1) * (jj & 1) % 2) * K2 % 2);
                int e491 = (int)((1LL * Kp1 * r491_i[i] % p1) * s491_j[jj] % p1);
                int e499 = (int)((1LL * Kp2 * r499_i[i] % p2) * s499_j[jj] % p2);
                long long E = (((long long)e2 * m2 % PHI) * inv_m2 % PHI + ((long long)e491 * m491 % PHI) * inv_m491 % PHI + ((long long)e499 * m499 % PHI) * inv_m499 % PHI) % PHI;
                add_mod((coef * powC[(int)E]) % MOD);
            }
        }
        else
        {
            // i not good -> pair with all j
            for (int jj = 0; jj < m; jj++)
            {
                long long coef = 1LL * a[i] * b[jj] % MOD;
                int e2 = (int)((1LL * (i & 1) * (jj & 1) % 2) * K2 % 2);
                int e491 = (int)((1LL * Kp1 * r491_i[i] % p1) * s491_j[jj] % p1);
                int e499 = (int)((1LL * Kp2 * r499_i[i] % p2) * s499_j[jj] % p2);
                long long E = (((long long)e2 * m2 % PHI) * inv_m2 % PHI + ((long long)e491 * m491 % PHI) * inv_m491 % PHI + ((long long)e499 * m499 % PHI) * inv_m499 % PHI) % PHI;
                add_mod((coef * powC[(int)E]) % MOD);
            }
        }
    }

    ans %= MOD;
    cout << (int)ans << '\n';
    return 0;
}
