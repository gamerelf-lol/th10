#include <windows.h>

struct MotherInf {
    u_char placeholder[0x64c];
    CRITICAL_SECTION locks[7];
    u_char lockDepths[7];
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