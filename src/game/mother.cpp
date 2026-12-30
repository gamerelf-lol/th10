#include "game/mother.h"

MotherInf g_Mother;

void MotherInf::stopSubThread() {
    subThread.stop();
}