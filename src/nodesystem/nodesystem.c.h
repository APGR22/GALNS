#ifndef _GALNS_NODESYSTEM_C_H_
#define _GALNS_NODESYSTEM_C_H_

#include <galns/nodesystem/nodesystem.h>
#include <galns/type.h>
#include <galns/io.h>
#include <galns/thread.h>
#include <galns/macro.h>
#include <stdint.h>
#include <stdbool.h>

#define GALNS_INTERNAL_MAX_NODESYSTEM_HEADER (GALNS_MAX_NODESYSTEM_METADATA_SIZE + 512)

typedef struct GALNS_Internal_NodesystemHeader
{
    unsigned char header_hash[GALNS_HASH_SIZE];

    void *metadata;

    GALNS_NodeIndex end_node_index;

    GALNS_Version version;

    size16_t max_node_flags_size;
    size16_t max_node_data_size;
    size16_t max_node_hash_size;
    size16_t node_size;
    size16_t metadata_size;

    bool is_little_endian;
} GALNS_Internal_NodesystemHeader;

typedef struct GALNS_Internal_Mutexes
{
    GALNS_MutexInterfaceType nodestream_set_eof_ops;
} GALNS_Internal_Mutexes;

struct GALNS_Nodesystem
{
    GALNS_IOInterface io_stream;
    GALNS_MutexInterface mutex_interface;
    GALNS_Internal_NodesystemHeader header;
    GALNS_Internal_Mutexes mutexes;
    GALNS_EOFOffset eof_offset;
};

size_t _GALNS_Internal_GetNodesystemHeaderSize();

#endif