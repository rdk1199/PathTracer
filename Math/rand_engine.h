#pragma once

#include <random>

class RandEngine
{  
public:

    RandEngine(int seed):
        gen_(seed)
    {}

    int rand_int_in_range(int low, int high)
    {
        // TODO: Can we avoid this division?
        return low + gen_() % (high-low + 1);
    }

    float rand_0_1_float()
    {
        return static_cast<float>(gen_())/gen_.max();
    }

    float rand_float_in_range(float low, float high)
    {
        return low + (high - low) * rand_0_1_float();
    }

    // return true with probability prob
    bool rand_flip(float prob)
    {
        return rand_0_1_float() <= prob;
    }

private:
    std::mt19937 gen_;
};