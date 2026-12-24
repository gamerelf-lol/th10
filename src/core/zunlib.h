#include <windows.h>
#include <limits.h>
#include <math.h>
#include <d3dx9.h>

#define PI 3.14159265f
#define TAU 6.2831853f

struct RngInf {
    u_short seed;
    u_int numDraws;
    u_short randShort();
    u_int randInt();
    u_int randInt2();
    u_int randSkip();
    float randFloat();
    float randFloatSigned();
};

struct CursorInf {
    int currEntry;
    int prevEntry;
    int numEntries;
    int savedEntries[16];
    int savedNumEntries[16];
    int depth;
    int disabledEntries[16];
    int wraps;
    int numDisabled;
    void push();
    void pop();
    int move(int amount);
};

struct GameSpeedInf {
    float scale;
    int numTimers;
};

struct TimerInf {
    int prevTime;
    int currTime;
    float exactTime;
    GameSpeedInf *speed;
    u_int flags;
    TimerInf();
    void setGameSpeed(GameSpeedInf &newSpeed);
    float getSpeedScale();
    void add(float amount);
    int increment();
};

struct WorkerThreadInf {
    HANDLE thread;
    u_int threadId;
    int stopRequested;
    int running;
    WorkerThreadInf();
    virtual ~WorkerThreadInf();
};

float addAngle(float angle, float delta);

float normalizeAngle(float angle);

void rotateVector(D3DXVECTOR3 &in, D3DXVECTOR3 &out, float angle);

bool checkWindowClass(char *className);

int getWindowsVersion();

u_char *copyTextLine(u_char *out, u_char *in, int size);

u_char sumBytes(u_char *data, int size);

u_short sumWordLowBytes(u_short *data, int size);

u_int sumDwordLowBytes(u_int *data, int size);