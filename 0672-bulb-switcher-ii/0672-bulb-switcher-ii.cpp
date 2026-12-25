class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) {
            return 1;
        }

        int m = min(n, 6);
        unordered_set<int> states;

        // Enumerate parity (0/1) of pressing each of the 4 buttons.
        for (int mask = 0; mask < 16; ++mask) {
            int paritySum = __builtin_popcount(static_cast<unsigned>(mask));
            if (paritySum > presses || (paritySum & 1) != (presses & 1)) {
                continue;
            }

            int b1 = (mask >> 0) & 1; // all bulbs
            int b2 = (mask >> 1) & 1; // even bulbs
            int b3 = (mask >> 2) & 1; // odd bulbs
            int b4 = (mask >> 3) & 1; // 3k + 1 bulbs

            int state = 0;
            for (int i = 1; i <= m; ++i) {
                int flips = b1;
                if (i % 2 == 0) flips ^= b2;
                if (i % 2 == 1) flips ^= b3;
                if ((i - 1) % 3 == 0) flips ^= b4;

                int bulbState = 1 ^ flips; // initially ON (1)
                state = (state << 1) | bulbState;
            }
            states.insert(state);
        }

        return static_cast<int>(states.size());
    }
};