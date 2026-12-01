
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    long long findGCD(long long a, long long b) {
        while (b != 0) {
            long long temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    long long findLCM(long long a, long long b) {
        return (a / findGCD(a, b)) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        long long lab = findLCM(a, b);
        long long lac = findLCM(a, c);
        long long lbc = findLCM(b, c);
        long long labc = findLCM(lab, c);

        auto countUgly = [&](long long x) -> long long {
            return x / a + x / b + x / c
                 - x / lab - x / lac - x / lbc
                 + x / labc;
        };

        long long lo = 1;
        long long hi = 2000000000LL;

        while (lo < hi) {

            long long mid = lo + (hi - lo) / 2;

            if (countUgly(mid) >= n) {
                hi = mid;
            }
            else {
                lo = mid + 1;
            }
        }

        return (int)lo;
    }
};
