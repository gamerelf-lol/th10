#include "core/zunlib.h"
#include "game/mother.h"

funcChainInf::funcChainInf() {
    callback = NULL;
    addedCallback = NULL;
    deletedCallback = NULL;
    priority = 0;
    flags &= ~1;
    node.initialize(this);
}

// unused
funcChainInf::funcChainInf(ChainCallback newCallback) {
    setCallback(newCallback);
    priority = 0;
    flags &= ~1;
    node.initialize(this);
}

funcChainInf::~funcChainInf() {
    callback = NULL;
    addedCallback = NULL;
    deletedCallback = NULL;
}

FuncCtrlInf::FuncCtrlInf() {
}

int FuncCtrlInf::addUpdate(funcChainInf *entry, int priority) {
    int result = 0;
    if (entry->addedCallback != NULL) {
        result = entry->addedCallback(entry->arg);
        entry->addedCallback = NULL;
    }
    g_Mother.enterLock(0);
    entry->priority = priority;
    LinkInf *curr = &updateHead.node;
    while (curr->next != NULL) {
        if (((funcChainInf *)curr->next->owner)->priority >= priority) {
            break;
        }
        curr = curr->next;
    }
    curr->insertAfter(&entry->node);
    g_Mother.leaveLock(0);
    return result;
}

int FuncCtrlInf::addDraw(funcChainInf *entry, int priority) {
    int result = 0;
    if (entry->addedCallback != NULL) {
        result = entry->addedCallback(entry->arg);
        entry->addedCallback = NULL;
    }
    g_Mother.enterLock(0);
    entry->priority = priority;
    LinkInf *curr = &drawHead.node;
    while (curr->next != NULL) {
        if (((funcChainInf *)curr->next->owner)->priority >= priority) {
            break;
        }
        curr = curr->next;
    }
    curr->insertAfter(&entry->node);
    g_Mother.leaveLock(0);
    return result;
}

int FuncCtrlInf::runUpdate() {
    int numUpdated;
    g_Mother.enterLock(0);
    restart:
        numUpdated = 0;
        LinkInf *node = updateHead.node.next;
        while (node != NULL) {
            LinkInf *next = node->next;
            funcChainInf *entry = (funcChainInf *)node->owner;
            if (entry->callback != NULL) {
                executeAgain:
                    if (entry->flags & CHAIN_RUNNING) {
                        g_Mother.leaveLock(0);
                        int result = entry->callback(entry->arg);
                        g_Mother.enterLock(0);
                        switch (result) {
                            case CHAIN_REMOVE:
                                remove(entry);
                                break;
                            case CHAIN_REPEAT:
                                goto executeAgain;
                            case CHAIN_EXIT:
                                numUpdated = 0;
                                goto loopExit;
                            case CHAIN_BREAK:
                                numUpdated = 1;
                                goto loopExit;
                            case CHAIN_ERROR:
                                numUpdated = -1;
                                goto loopExit;
                            case CHAIN_RESTART:
                                goto restart;
                            case CHAIN_RUN_DELETED:
                                if (entry->deletedCallback != NULL) {
                                    entry->deletedCallback(entry->arg);
                                }
                                break;
                        }
                    }
                    numUpdated++;
            }
            node = next;
        }
    loopExit:
        g_Mother.leaveLock(0);
        return numUpdated;
}

int FuncCtrlInf::runDraw() {
    g_Mother.enterLock(0);
    int numDrawn = 0;
    LinkInf *node = drawHead.node.next;
    while (node != NULL) {
        LinkInf *next = node->next;
        funcChainInf *entry = (funcChainInf *)node->owner;
        if (entry->callback != NULL) {
            executeAgain:
                if (entry->flags & CHAIN_RUNNING) {
                    g_Mother.leaveLock(0);
                    int result = entry->callback(entry->arg);
                    g_Mother.enterLock(0);
                    switch (result) {
                        case CHAIN_REMOVE:
                            remove(entry);
                            break;
                        case CHAIN_REPEAT:
                            goto executeAgain;
                        case CHAIN_EXIT:
                            numDrawn = 0;
                            goto loopExit;
                        case CHAIN_BREAK:
                            numDrawn = 1;
                            goto loopExit;
                        case CHAIN_ERROR:
                            numDrawn = -1;
                            goto loopExit;
                    }
                }
                numDrawn++;
        }
        node = next;
    }
    loopExit:
        g_Mother.leaveLock(0);
        return numDrawn;
}

void FuncCtrlInf::clearList(funcChainInf *head) {
    LinkInf *node = head->node.next;
    while (node != NULL) {
        LinkInf *next = node->next;
        funcChainInf *entry = (funcChainInf *)node->owner;
        lockAndRemove(entry);
        node = next;
    }
}

void FuncCtrlInf::removeAll() {
    g_Mother.stopSubThread();
    clearList(&updateHead);
    clearList(&drawHead);
}

funcChainInf *FuncCtrlInf::createEntry(ChainCallback callback) {
    funcChainInf *entry = new funcChainInf;
    entry->setCallback(callback);
    entry->flags |= CHAIN_HEAP;
    return entry;
}

void FuncCtrlInf::lockAndRemove(funcChainInf *entry) {
    if (entry == NULL) {
        return;
    }
    g_Mother.enterLock(0);
    remove(entry);
    g_Mother.leaveLock(0);
}

void FuncCtrlInf::remove(funcChainInf *entry) {
    if (entry == NULL) {
        return;
    }
    LinkInf *node = &updateHead.node;
    while (node != NULL && node->owner != entry) {
        node = node->next;
    }
    if (node == NULL) {
        node = &drawHead.node;
        while (node != NULL && node->owner != entry) {
            node = node->next;
        }
        if (node == NULL) {
            return;
        }
    }
    if (node->prev == NULL) {
        return;
    }
    node->unlink();
    entry->callback = NULL;
    if (entry->flags & CHAIN_HEAP) {
        delete entry;
    }
}

funcChainInf *FuncCtrlInf::registerUpdate(void *arg, int priority, ChainCallback callback) {
    funcChainInf *entry = createEntry(callback);
    entry->arg = arg;
    entry->flags |= CHAIN_RUNNING;
    g_FuncCtrl->addUpdate(entry, priority);
    return entry;
}

funcChainInf *FuncCtrlInf::registerDraw(void *arg, int priority, ChainCallback callback) {
    funcChainInf *entry = createEntry(callback);
    entry->arg = arg;
    entry->flags |= CHAIN_RUNNING;
    g_FuncCtrl->addDraw(entry, priority);
    return entry;
}

funcChainInf *FuncCtrlInf::registerUpdateStopped(void *arg, int priority, ChainCallback callback) {
    funcChainInf *entry = createEntry(callback);
    entry->arg = arg;
    entry->flags &= ~CHAIN_RUNNING;
    g_FuncCtrl->addUpdate(entry, priority);
    return entry;
}

funcChainInf *FuncCtrlInf::registerDrawStopped(void *arg, int priority, ChainCallback callback) {
    funcChainInf *entry = createEntry(callback);
    entry->arg = arg;
    entry->flags &= ~CHAIN_RUNNING;
    g_FuncCtrl->addDraw(entry, priority);
    return entry;
}

u_short detectJoystick() {
    JOYINFOEX info;
    info.dwSize = sizeof(info);
    info.dwFlags = JOY_RETURNALL;
    if (joyGetPosEx(0, &info) != JOYERR_NOERROR && joyGetPosEx(1, &info) != JOYERR_NOERROR) {
        g_Log.append(LOG_NO_JOYSTICK);
        return 1;
    }
    joyGetDevCaps(0, g_JoystickCaps, sizeof(JOYCAPS));
    return 0;
}

char *LogInf::append(char *format, ...) {
    char text[0x2000];
    va_list args;
    g_Mother.enterLock(3);
    va_start(args, format);
    vsprintf(text, format, args);
    size_t length = strlen(text);
    if (bufferEnd + length < &buffer[sizeof(buffer) - 1]) {
        strcpy(bufferEnd, text);
        bufferEnd += length;
        *bufferEnd = '\0';
    }
    g_Mother.leaveLock(3);
    return format;
}

// latter portion of the file

u_short RngInf::randShort() {
    u_short temp = (seed ^ 0x9630) - 0x6553;
    seed = (temp >> 14) + (temp << 2);
    numDraws++;
    return seed;
}

u_int RngInf::randInt() {
    return (u_int)randShort() << 16 | randShort();
}

// unused copy of RngInf::randInt()
u_int RngInf::randInt2() {
    return (u_int)randShort() << 16 | randShort();
}

// unused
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

void rotateVector(D3DXVECTOR3 *in, D3DXVECTOR3 *out, float angle) {
    float sin = sinf(angle);
    float cos = cosf(angle);
    out->x = cos * in->x - sin * in->y;
    out->y = sin * in->x + cos * in->y;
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
        default:
            return -1;
    }
}

void CursorInf::push() {
    savedEntries[depth] = currEntry;
    savedNumEntries[depth] = numEntries;
    depth++;
    if (depth >= 16) {
        depth = 15;
    }
    numDisabled = 0;
}

void CursorInf::pop() {
    depth--;
    if (depth < 0) {
        depth = 0;
    }
    currEntry = savedEntries[depth];
    numEntries = savedNumEntries[depth];
    numDisabled = 0;
}

int CursorInf::move(int amount) {
    if (numEntries <= 0) {
        return currEntry;
    }
    retry:
        currEntry += amount;
        while (currEntry >= numEntries) {
            if (wraps) {
                currEntry -= numEntries;
            } else {
                currEntry = numEntries - 1;
            }
        }
        while (currEntry < 0) {
            if (wraps) {
                currEntry += numEntries;
            } else {
                currEntry = 0;
            }
        }
        for (int i = 0; i < numDisabled; i++) {
            if (disabledEntries[i] == currEntry) {
                goto retry;
            }
        }
        return currEntry;
}

TimerInf::TimerInf() {
    flags &= ~1;
}

// unused
void TimerInf::setGameSpeed(GameSpeedInf *newSpeed) {
    if (speed != NULL) {
        speed->numTimers--;
    }
    speed = newSpeed;
}

void TimerInf::add(float amount) {
    prevTime = currTime;
    if (speed->scale > 0.99f && speed->scale < 1.01f) {
        exactTime += amount;
    } else {
        exactTime += amount * speed->scale;
    }
    currTime = (int)exactTime;
}

int TimerInf::increment() {
    prevTime = currTime;
    if (speed->scale > 0.99f && speed->scale < 1.01f) {
        currTime++;
        exactTime += 1.0f;
    } else {
        exactTime += speed->scale;
        currTime = (int)exactTime;
    }
    return currTime;
}

float TimerInf::getSpeedScale() {
    return speed->scale;
}

// unused
u_char *copyTextLine(u_char *out, u_char *in, int size) {
    memset(out, 0, size);
    for (int i = 0; *in != '\n' && *in != '\r' && size != 0; in++, size--) {
        out[i++] = *in;
        if ((*in >= 0x81 && *in <= 0x9f) || (*in >= 0xe0 && *in <= 0xfc)) {
            in++;
            size--;
            out[i++] = *in;
        }
    }
    while (*in == '\n' || *in == '\r') {
        in++;
    }
    return in;
}

// unused
u_char sumBytes(u_char *data, int size) {
    u_char sum = 0;
    while (size != 0) {
        sum += *data++;
        size--;
    }
    return sum;
}

// unused
u_short sumWordLowBytes(u_short *data, int size) {
    u_short sum = 0;
    u_short *word = data;
    size -= size & 1;
    for (int i = 0; i < size; i += 2) {
        sum = (u_char)(sum + *word);
        word++;
    }
    return sum;
}

// unused
u_int sumDwordLowBytes(u_int *data, int size) {
    u_int sum = 0;
    u_int *dword = data;
    size -= size & 3;
    for (int i = 0; i < size; i += 4) {
        sum = (u_char)(sum + *dword);
        dword++;
    }
    return sum;
}

WorkerThreadInf::WorkerThreadInf() {
    thread = NULL;
    threadId = 0;
    stopRequested = 0;
    running = 0;
}

WorkerThreadInf::~WorkerThreadInf() {
    stop();
}

void WorkerThreadInf::stop() {
    if (thread == NULL) {
        return;
    }
    stopRequested = 1;
    running = 0;
    while (WaitForSingleObject(thread, 200) == WAIT_TIMEOUT) {
        stopRequested = 1;
        running = 0;
        Sleep(1);
    }
    CloseHandle(thread);
    thread = NULL;
    entryPoint = NULL;
}