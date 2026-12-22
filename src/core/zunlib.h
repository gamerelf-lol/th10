#include <windows.h>
#include <limits.h>

#define PI 3.14159265f
#define TAU 6.2831853f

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

float addAngle(float angle, float delta);
float normalizeAngle(float angle);