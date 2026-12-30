#pragma once
#include "core/zunlib.h"

struct MotherInf {
    u_char placeholder[0x62c];
    WorkerThreadInf subThread;
    u_char placeholder2[4];
    CRITICAL_SECTION locks[7];
    u_char lockDepths[7];
    void stopSubThread();
    void enterLock(int index) {
        EnterCriticalSection(&locks[index]);
        lockDepths[index]++;
    }
    void leaveLock(int index) {
        LeaveCriticalSection(&locks[index]);
        lockDepths[index]--;
    }
};

extern MotherInf g_Mother;