#include "mutex.h"

static osMutexId_t g_distMutex;
static osMutexId_t g_tempMutex;

void mutex_init(void)
{
  g_distMutex = osMutexNew(NULL);
  g_tempMutex = osMutexNew(NULL);
}

void lock_dist(void)   { osMutexAcquire(g_distMutex, osWaitForever); }
void unlock_dist(void) { osMutexRelease(g_distMutex); }

void lock_temp(void)   { osMutexAcquire(g_tempMutex, osWaitForever); }
void unlock_temp(void) { osMutexRelease(g_tempMutex); }
