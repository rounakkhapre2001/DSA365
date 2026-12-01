class Solution {
    long long safeLcm(long long x, long long y, long long cap) {
        if (x > cap || y > cap) return cap + 1;
        long long g = std::gcd(x, y);
        __int128 res = (__int128)(x / g) * y;
        return (res > cap) ? (cap + 1) : static_cast<long long>(res);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long MAX_VAL = 2000000000LL;
        long long ab = safeLcm(a, b, MAX_VAL);
        long long ac = safeLcm(a, c, MAX_VAL);
        long long bc = safeLcm(b, c, MAX_VAL);
        long long abc = safeLcm(ab, c, MAX_VAL);

        auto countUgly = [&](long long x) -> long long {
            return (x / a) + (x / b) + (x / c)
                 - (x / ab) - (x / ac) - (x / bc)
                 + (x / abc);
        };

        long long lo = 1, hi = MAX_VAL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (countUgly(mid) >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return static_cast<int>(lo);
    }
};