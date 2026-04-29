#include "random.h"

#include <iostream>
#include <algorithm>
#include <cmath>

namespace jrand
{
    Random::Random(i64 seed)
    {
        setSeed(seed);
    }

    void Random::setSeed(i64 seed)
    {
        this->seed = (seed ^ 0x5DEECE66DL) & ((1L << 48) - 1);
    };

    i64 Random::getSeed()
    {
        return seed;
    }

    int Random::next(int bits)
    {
        this->seed = (seed * 0x5DEECE66DL + 0xBL) & ((1L << 48) - 1);
        return (int)(seed >> (48 - bits));
    };

    int Random::nextInt()
    {
        return next(32);
    };

    void Random::nextBytes(std::vector<ui8> &bytes)
    {
        for (int i = 0; i < (int)bytes.size(); )
        {
            for (int rnd = nextInt(), n = std::min((int)bytes.size() - i, 4); n-- > 0; rnd >>= 8)
            {
                bytes[i++] = (ui8) rnd;
            }
        }
    }

    i64 Random::nextLong()
    {
        return ((i64)next(32) << 32) + next(32);
    }

    bool Random::nextBoolean()
    {
        return next(1) != 0;
    }

    float Random::nextFloat()
    {
        return next(24) / ((float)(1 << 24));
    }

    double Random::nextDouble()
    {
        return (((i64)next(26) << 27) + next(27)) / (double)(1LL << 53);
    }

    double Random::nextGaussian()
    {
        if (haveNextNextGaussian)
        {
            haveNextNextGaussian = false;
            return nextNextGaussian;
        }
        else
        {
            double v1, v2, s;
            do
            {
                v1 = 2 * nextDouble() - 1;
                v2 = 2 * nextDouble() - 1;
                s = v1 * v1 + v2 * v2;
            } while (s >= 1 || s == 0);
            double multiplier = std::sqrt(-2 * std::log(s)/s);
            nextNextGaussian = v2 * multiplier;
            haveNextNextGaussian = true;
            return v1 * multiplier;
        }
    }
}