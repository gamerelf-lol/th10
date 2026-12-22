#include "core/zunlib.h"

u_short RngInf::randShort() {
    u_short temp = (seed ^ 38448) - 25939;
    seed = (temp >> 14) + (temp << 2);
    count++;
    return seed;
}

u_int RngInf::randInt() {
    return (u_int)randShort() << 16 | randShort();
}

// unused copy of RngInf::randInt()
u_int RngInf::randInt2() {
    return (u_int)randShort() << 16 | randShort();
}

u_int RngInf::randSkip() {
    u_short result[4];
    result[0] = randShort();
    result[1] = randShort();
    result[2] = randShort();
    result[3] = randShort();
    return *(u_int *)result;
}

float RngInf::randFloat() {
    return (float)randInt() / (float)UINT_MAX;
}

float RngInf::randFloatSigned() {
    return (float)randInt() / (float)INT_MAX - 1.0f;
}