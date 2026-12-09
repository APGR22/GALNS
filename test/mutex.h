#ifndef _TEST_MUTEX_H_
#define _TEST_MUTEX_H_

#include <galns/galns.h>
#include <stdlib.h>
#include <stdio.h>

#ifdef GALNS_PLATFORM_WINDOWS
#   include <synchapi.h>
#elif defined(GALNS_PLATFORM_LINUX)
#endif

GALNS_MutexInterfaceType _mutex_create()
{
    puts("--- MUTEX CREATE");

#ifdef GALNS_PLATFORM_WINDOWS
    PSRWLOCK p_srwlock = malloc(sizeof(SRWLOCK));
    if (!p_srwlock) return NULL;

    InitializeSRWLock(p_srwlock);

    return p_srwlock;
#elif defined(GALNS_PLATFORM_LINUX)
#endif
}

int _mutex_lock(GALNS_MutexInterfaceType mutex)
{
    puts("--- MUTEX LOCK");

    if (mutex == GALNS_NULL_MUTEX_INTERFACE_TYPE) return -1;

#ifdef GALNS_PLATFORM_WINDOWS
    AcquireSRWLockExclusive((PSRWLOCK) mutex);
#elif defined(GALNS_PLATFORM_LINUX)
#endif

    return 0;
}

int _mutex_unlock(GALNS_MutexInterfaceType mutex)
{
    puts("--- MUTEX UNLOCK");

    if (mutex == GALNS_NULL_MUTEX_INTERFACE_TYPE) return -1;

#ifdef GALNS_PLATFORM_WINDOWS
    ReleaseSRWLockExclusive((PSRWLOCK) mutex);
#elif defined(GALNS_PLATFORM_LINUX)
#endif

    return 0;
}

void _mutex_destroy(GALNS_MutexInterfaceType mutex)
{
    puts("--- MUTEX DESTROY");

    if (mutex == GALNS_NULL_MUTEX_INTERFACE_TYPE) return;

#ifdef GALNS_PLATFORM_WINDOWS
    free(mutex);
#elif defined(GALNS_PLATFORM_LINUX)
#endif
}

#endif