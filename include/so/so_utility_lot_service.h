#pragma once

#include <so/so_array.h>

// HYPOTHESIS: the lottery helper of sora_melee; lotRate(rate) is true with the given probability (0..1).
class soUtilityLotService {
public:
    static bool lotSimple(int percent);
    static bool lotRate(float rate);
    static int lotTable(soArray<float>* weights);
};
