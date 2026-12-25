class Solution {
public:
    int flipLights(int n, int presses) {
        set<int> states;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0) {
                continue;
            }

            int state = 0;

            for (int i = 0; i < min(n, 6); i++) {
                bool on = true;

                // Button 1: Flip all bulbs
                if (mask & 1)
                    on = !on;

                // Button 2: Flip even bulbs
                if ((mask & 2) && (i + 1) % 2 == 0)
                    on = !on;

                // Button 3: Flip odd bulbs
                if ((mask & 4) && (i + 1) % 2 == 1)
                    on = !on;

                // Button 4: Flip bulbs at 3k + 1
                if ((mask & 8) && i % 3 == 0)
                    on = !on;

                if (on)
                    state |= (1 << i);
            }

            states.insert(state);
        }

        return states.size();
    }
};
