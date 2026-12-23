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

// also normalizes the angle
float addAngle(float angle, float delta) {
    int i = 0;
    angle += delta;
    while (angle > PI) {
        angle -= TAU;
        if (i++ > 32) {
            break;
        }
    }
    while (angle < -PI) {
        angle += TAU;
        if (i++ > 32) {
            break;
        }
    }
    return angle;
}

float normalizeAngle(float angle) {
    int i = 0;
    while (angle > PI) {
        angle -= TAU;
        if (i++ > 32) {
            break;
        }
    }
    while (angle < -PI) {
        angle += TAU;
        if (i++ > 32) {
            break;
        }
    }
    return angle;
}

// unused
void rotateVector(D3DXVECTOR3 &vector, D3DXVECTOR3 &out, float angle) {
    float sin = sinf(angle);
    float cos = cosf(angle);
    out.x = cos * vector.x - sin * vector.y;
    out.y = sin * vector.x + cos * vector.y;
}

// unused
bool checkWindowClass(char *className) {
    return FindWindowA(className, NULL) != NULL;
}

// unused
int getWindowsVersion() {
    OSVERSIONINFO info;
    memset(&info, 0, sizeof(OSVERSIONINFO));
    info.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
    GetVersionEx(&info);
    switch (info.dwPlatformId) {
        default:
            return -1;
        case VER_PLATFORM_WIN32s:
            return 31;
        case VER_PLATFORM_WIN32_WINDOWS:
            if (info.dwMajorVersion == 4) {
                if (info.dwMinorVersion != 0) {
                    return 98;
                }
                return 95;
            }
            return info.dwMajorVersion * 100 + info.dwMinorVersion;
        case VER_PLATFORM_WIN32_NT:
            if (info.dwMajorVersion == 5) {
                return 2000;
            }
            return info.dwMajorVersion * 1000 + info.dwMinorVersion * 10;
    }
}

void CursorInf::push() {
    savedCurrent[depth] = current;
    savedCount[depth] = count;
    depth++;
    if (depth >= 16) {
        depth = 15;
    }
    disabledCount = 0;
}

void CursorInf::pop() {
    depth--;
    if (depth < 0) {
        depth = 0;
    }
    current = savedCurrent[depth];
    count = savedCount[depth];
    disabledCount = 0;
}

int CursorInf::move(int amount) {
    if (count <= 0) {
        return current;
    }
    retry:
        current += amount;
        while (current >= count) {
            if (wraps) {
                current -= count;
            } else {
                current = count - 1;
            }
        }
        while (current < 0) {
            if (wraps) {
                current += count;
            } else {
                current = 0;
            }
        }
        for (int i = 0; i < disabledCount; i++) {
            if (disabled[i] == current) {
                goto retry;
            }
        }
        return current;
}

// unused
TimerInf::TimerInf() {
    flags &= ~1;
}

// unused
void TimerInf::setGameSpeed(GameSpeedInf &newSpeed) {
    if (speed != NULL) {
        speed->counter--;
    }
    speed = &newSpeed;
}