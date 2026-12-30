#pragma once

#include <windows.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <d3dx9.h>

#define PI 3.14159265f
#define TAU 6.2831853f

typedef int (__fastcall *ChainCallback)(void *arg);

#define CHAIN_REMOVE 0
#define CHAIN_CONTINUE 1
#define CHAIN_REPEAT 2
#define CHAIN_BREAK 3
#define CHAIN_EXIT 4
#define CHAIN_ERROR 5
#define CHAIN_RESTART 6
#define CHAIN_RUN_DELETED 7

#define CHAIN_HEAP 1
#define CHAIN_RUNNING 2

struct LinkInf {
    void *owner;
    LinkInf *next;
    LinkInf *prev;
    void initialize(void *newOwner) {
        owner = newOwner;
        next = NULL;
        prev = NULL;
    }
    void unlink() {
        if (next != NULL) {
            next->prev = prev;
        }
        if (prev != NULL) {
            prev->next = next;
        }
        next = NULL;
        prev = NULL;
    }
    void insertAfter(LinkInf *node) {
        if (next != NULL) {
            node->next = next;
            next->prev = node;
        }
        next = node;
        node->prev = this;
    }
};

struct funcChainInf {
    int priority;
    u_int flags;
    ChainCallback callback;
    ChainCallback addedCallback;
    ChainCallback deletedCallback;
    LinkInf node;
    void *arg;
    void setCallback(ChainCallback newCallback) {
        callback = newCallback;
        addedCallback = NULL;
        deletedCallback = NULL;
    }
    funcChainInf();
    funcChainInf(ChainCallback newCallback);
    ~funcChainInf();
};

struct FuncCtrlInf {
    funcChainInf updateHead;
    funcChainInf drawHead;
    FuncCtrlInf();
    int runUpdate();
    int runDraw();
    void clearList(funcChainInf *head);
    void removeAll();
    static funcChainInf *createEntry(ChainCallback callback);
    void lockAndRemove(funcChainInf *entry);
    void remove(funcChainInf *entry);
    static funcChainInf *registerUpdate(void *arg, int priority, ChainCallback callback);
    static funcChainInf *registerDraw(void *arg, int priority, ChainCallback callback);
    static funcChainInf *registerUpdateStopped(void *arg, int priority, ChainCallback callback);
    static funcChainInf *registerDrawStopped(void *arg, int priority, ChainCallback callback);
    int addUpdate(funcChainInf *entry, int priority);
    int addDraw(funcChainInf *entry, int priority);
};

extern FuncCtrlInf *g_FuncCtrl;

struct LogInf {
    char buffer[0x2000];
    char *bufferEnd;
    u_char fatal;
    char *append(char *format, ...);
};

extern LogInf g_Log;
extern JOYCAPS g_JoystickCaps[2];

#define LOG_NO_JOYSTICK "使えるパッドが存在しないようです、残念\r\n"

u_short detectJoystick();

// latter portion of the file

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
    void setGameSpeed(GameSpeedInf *newSpeed);
    void add(float amount);
    int increment();
    float getSpeedScale();
};

struct WorkerThreadInf {
    HANDLE thread;
    u_int threadId;
    int stopRequested;
    int running;
    int unused;
    void *entryPoint;
    WorkerThreadInf();
    virtual ~WorkerThreadInf();
    void stop();
};

// latter portion of the file

float addAngle(float angle, float delta);

float normalizeAngle(float angle);

void rotateVector(D3DXVECTOR3 *in, D3DXVECTOR3 *out, float angle);

bool checkWindowClass(char *className);

int getWindowsVersion();

u_char *copyTextLine(u_char *out, u_char *in, int size);

u_char sumBytes(u_char *data, int size);

u_short sumWordLowBytes(u_short *data, int size);

u_int sumDwordLowBytes(u_int *data, int size);