#ifndef _GALNS_THREAD_H_
#define _GALNS_THREAD_H_

#define GALNS_NULL_MUTEX_INTERFACE_TYPE ((void *)0)

typedef void *GALNS_MutexInterfaceType;

// currently not used for recursive
// but used in exclusive and not shared (R/W)
typedef struct GALNS_MutexInterface
{
    GALNS_MutexInterfaceType (* create)();
    int (* lock)(GALNS_MutexInterfaceType mutex);
    int (* unlock)(GALNS_MutexInterfaceType mutex);
    void (* destroy)(GALNS_MutexInterfaceType mutex);
} GALNS_MutexInterface;

#endif