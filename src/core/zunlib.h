#include <windows.h>
#include <limits.h>

struct RngInf {
    u_short seed;
    u_int count;
    u_short randShort();
    u_int randInt();
    u_int randInt2();
    u_int randSkip();
    float randFloat();
    float randFloatSigned();
};