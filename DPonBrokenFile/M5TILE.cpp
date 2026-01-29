#include <stdio.h>
int main()
{
    long a = 8, b = 95, c = 1183, d = 14824;
    printf("%ld\n%ld\n%ld\n%ld\n", a, b, c, d);
    int i;
    for (i = 4; i < 17; i++)
    {
        long e = 15 * d - 32 * c + 15 * b - a;
        printf("%ld\n", e);
        a = b;
        b = c;
        c = d;
        d = e;
    }
}
