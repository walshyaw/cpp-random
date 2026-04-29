#ifndef RANDOM_H
#define RANDOM_H

#include <stdint.h>
#include <vector>

namespace jrand
{
    typedef int64_t i64;
    typedef uint8_t ui8;

    class Random
    {
        private:
            i64      seed;
            bool     haveNextNextGaussian = false;
            double   nextNextGaussian;

        public:
            Random(i64 seed);
            void    setSeed(i64 seed);
            i64     getSeed();
            int     next(int bits);
            int     nextInt();
            void    nextBytes(std::vector<ui8> &bytes);
            i64     nextLong();
            bool    nextBoolean();
            float   nextFloat();
            double  nextDouble();
            double  nextGaussian();
    };
}

#endif