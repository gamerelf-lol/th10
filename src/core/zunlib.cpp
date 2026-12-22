#include "core/zunlib.h"

u_short RngInf::randShort() {
    u_short temp = (seed ^ 38448) - 25939;
    seed = (temp >> 14) + (temp << 2);
    count++;
    return seed;
}

u_int RngInf::randInt() {
    return ((u_int)randShort() << 16) | randShort();
}

// unused copy of RngInf::randInt()
u_int RngInf::randInt2() {
    return ((u_int)randShort() << 16) | randShort();
}