#ifndef _GALNS_TYPE_H_
#define _GALNS_TYPE_H_

#ifdef GALNS_PLATFORM_LINUX
#   ifndef _LARGEFILE64_SOURCE
#       define _LARGEFILE64_SOURCE
#   endif
#endif

#include <stdint.h>
#include <sys/types.h>
#include <stdatomic.h>

typedef unsigned short size16_t;
typedef unsigned char size8_t;

typedef unsigned int GALNS_NodeIndex;
typedef atomic_uint GALNS_AtomicNodeIndex;
typedef off64_t GALNS_EOFOffset;
typedef _Atomic(off64_t) GALNS_AtomicEOFOffset;
typedef long long int GALNS_NodeIndexOrError;

typedef struct GALNS_Version
{
    uint8_t major;
    uint8_t minor;
    uint8_t patch;
} GALNS_Version;

#endif