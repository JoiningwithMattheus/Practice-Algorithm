## Build modular inv
```cpp
inv[1] = 1;
for(int i=2; i<=n; i++){
    inv[i] = MOD - (MOD/i) * inv[MOD%i] % MOD;
}
```

## Build inv fact
```cpp
invfac[0] = 1;
for(int i=1; i<=n; i++){
    invfac[i] = invfac[i-1] * inv[i] % MOD;
}
```

## Cnk
```cpp
C(n, k) = (fact[n] * invfac[k] % MOD) * invfac[n-k] % MOD);
```

## Find modular inverse if m is prime
# use little Fermat a^(-1) = a^(m-2) MOD m
```cpp
int powmod(long long a, long long e){
    long long r = 1 % m;
    a %= m;
    while(e){
        if(e & 1) r = (r * a) % m;
        a = (a * a) % mod;
        e >>= 1;
    }
    return r;
}
-> powmod(a, m-2);
```

## Find modular inverse if m is not prime
```cpp
int gcd(int a, int b, int &x, int &y){
    if(b == 0){
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int g = gcd(b, a%b, x1, y1);
    x1 = y1;
    y1 = x1 - y1 * a /b;
    return g;
}
if(g == 1)
-> MI is x (non-negative);
```

![Polynomial Form Faulhaber's](image-1.png)

![Langrange](image-2.png)