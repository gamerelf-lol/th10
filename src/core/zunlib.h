#include <windows.h>
#include <limits.h>
#include <math.h>
#include <d3dx9.h>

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

struct CursorInf {
    int current;
    int previous;
    int count;
    int savedCurrent[16];
    int savedCount[16];
    int depth;
    int disabled[16];
    int wraps;
    int disabledCount;
    void push();
    void pop();
    int move(int amount);
};

struct GameSpeedInf {
    float value;
    int counter;
};

struct TimerInf {
    int previous;
    int current;
    float currentF;
    GameSpeedInf *speed;
    u_int flags;
    TimerInf();
    void setGameSpeed(GameSpeedInf &newSpeed);
};

float addAngle(float angle, float delta);
float normalizeAngle(float angle);

void rotateVector(D3DXVECTOR3 &vector, D3DXVECTOR3 &out, float angle);

bool checkWindowClass(char *className);

int getWindowsVersion();