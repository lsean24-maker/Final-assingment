#include "Player.h"
#include "Team.h"
#include "Game.h"

// ===== simple deterministic RNG (no <random> allowed) =====

static int lcg_step(int& state)
{
    // classic linear congruential generator
    state = (1103515245 * state + 12345) & 0x7fffffff;
    return state;
}

int observeUniformInt(int min, int max, int seed)
{
    // handle bad ranges gracefully
    if (min > max) {
        int tmp = min;
        min = max;
        max = tmp;
    }

    int span = max - min + 1;
    if (span <= 0) {
        span = 1;
    }

    int s = seed;
    int r = lcg_step(s);
    return min + (r % span);
}

bool observeBernoulli(double p, int seed)
{
    if (p <= 0.0) return false;
    if (p >= 1.0) return true;

    int s = seed;
    int r = lcg_step(s) % 1000000;              // 0 .. 999,999
    int threshold = static_cast<int>(p * 1000000.0);

    return r < threshold;
}
