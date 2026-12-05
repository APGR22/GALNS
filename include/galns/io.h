#ifndef _GALNS_IO_H_
#define _GALNS_IO_H_

#include "macro.h"

#ifdef GALNS_PLATFORM_LINUX
#   ifndef _LARGEFILE64_SOURCE
#       define _LARGEFILE64_SOURCE
#   endif
#   ifndef __USE_LARGEFILE64
#       define __USE_LARGEFILE64
#   endif
#endif

#include <stdint.h>
#include <sys/types.h>

#define GALNS_IO_OPENMODE_NEW 0
#define GALNS_IO_OPENMODE_LOAD 1

typedef int GALNS_IO_OPENMODE;

typedef struct GALNS_IOInterface
{
    int (* open)(const char *filename, GALNS_IO_OPENMODE mode);
    ssize_t (* read)(off64_t offset, void *dst, size_t size);
    ssize_t (* write)(off64_t offset, void *src, size_t size);
    ssize_t (* set_eof)(uint64_t length);
    ssize_t (* size)();
    int (* close)();
} GALNS_IOInterface;

#endif