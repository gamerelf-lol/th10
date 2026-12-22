#include <windows.h>

struct RngInf {
    u_short seed;
    u_int count;
    u_short randShort();
    u_int randInt();
    u_int randInt2();
};