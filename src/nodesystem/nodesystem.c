#include <galns/nodesystem/nodesystem.h>
#include <galns/macro.h>
#include <galns/system.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include "nodesystem.c.h"
#include "nodestream.c.h"
#include "../debug.c.h"
#include "../galns.c.h"

size_t _GALNS_Internal_GetNodesystemHeaderSize()
{
    GALNS_Nodesystem *dummy = NULL;

    return 0ULL
        + sizeof(dummy->header.version)
        + sizeof(dummy->header.is_little_endian)
        + sizeof(dummy->header.max_node_flags_size)
        + sizeof(dummy->header.max_node_data_size)
        + sizeof(dummy->header.max_node_hash_size)
        + sizeof(dummy->header.node_size)
        + sizeof(dummy->header.metadata_size)
        + sizeof(dummy->header.end_node_index)
        + GALNS_MAX_NODESYSTEM_METADATA_SIZE
        + sizeof(dummy->header.header_hash)
    ;
}

int __GALNS_Internal_ConvertNodesystemHeader2Bin(void *dst, GALNS_Nodesystem *nodesystem)
{
    if (!dst) return -1;
    if (!nodesystem) return -2;

    off_t offset = 0;
    size16_t member_size = 0;

    member_size = sizeof(nodesystem->header.version.major);
    memcpy(dst + offset, &(nodesystem->header.version.major), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.version.minor);
    memcpy(dst + offset, &(nodesystem->header.version.minor), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.version.patch);
    memcpy(dst + offset, &(nodesystem->header.version.patch), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.is_little_endian);
    memcpy(dst + offset, &(nodesystem->header.is_little_endian), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.max_node_flags_size);
    memcpy(dst + offset, &(nodesystem->header.max_node_flags_size), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.max_node_data_size);
    memcpy(dst + offset, &(nodesystem->header.max_node_data_size), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.max_node_hash_size);
    memcpy(dst + offset, &(nodesystem->header.max_node_hash_size), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.node_size);
    memcpy(dst + offset, &(nodesystem->header.node_size), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.metadata_size);
    memcpy(dst + offset, &(nodesystem->header.metadata_size), member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.end_node_index);
    memcpy(dst + offset, &(nodesystem->header.end_node_index), member_size);
    offset += member_size;

    member_size = nodesystem->header.metadata_size;
    memcpy(dst + offset, nodesystem->header.metadata, member_size);
    offset += GALNS_MAX_NODESYSTEM_METADATA_SIZE;

    member_size = sizeof(nodesystem->header.header_hash);
    memcpy(dst + offset, &(nodesystem->header.header_hash), member_size);
    offset += member_size;

    return 0;
}

int __GALNS_Internal_ConvertBin2NodesystemHeader(GALNS_Nodesystem *nodesystem, void *src)
{
    if (!nodesystem) return -1;
    if (!src) return -2;

    off_t offset = 0;
    size16_t member_size = 0;

    member_size = sizeof(nodesystem->header.version.major);
    memcpy(&(nodesystem->header.version.major), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.version.minor);
    memcpy(&(nodesystem->header.version.minor), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.version.patch);
    memcpy(&(nodesystem->header.version.patch), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.is_little_endian);
    memcpy(&(nodesystem->header.is_little_endian), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.max_node_flags_size);
    memcpy(&(nodesystem->header.max_node_flags_size), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.max_node_data_size);
    memcpy(&(nodesystem->header.max_node_data_size), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.max_node_hash_size);
    memcpy(&(nodesystem->header.max_node_hash_size), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.node_size);
    memcpy(&(nodesystem->header.node_size), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.metadata_size);
    memcpy(&(nodesystem->header.metadata_size), src + offset, member_size);
    offset += member_size;

    member_size = sizeof(nodesystem->header.end_node_index);
    memcpy(&(nodesystem->header.end_node_index), src + offset, member_size);
    offset += member_size;

    member_size = nodesystem->header.metadata_size;
    memcpy(nodesystem->header.metadata, src + offset, member_size);
    offset += GALNS_MAX_NODESYSTEM_METADATA_SIZE;

    member_size = sizeof(nodesystem->header.header_hash);
    memcpy(&(nodesystem->header.header_hash), src + offset, member_size);
    offset += member_size;

    return 0;
}

ssize_t __GALNS_Internal_HashNodesystemHeader(unsigned char *dst, GALNS_Internal_NodesystemHeader *nodesystemheader)
{
    if (!dst) return -1;
    if (!nodesystemheader) return -2;

    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (!ctx) return -3;

    /* INIT */

    int ret = 1;
    unsigned char buffer[EVP_MAX_MD_SIZE] = {0};
    unsigned int length = 0;

    /* CODE */

    ret = EVP_DigestInit_ex2(ctx, __galns_hash_md, NULL);
    if (ret != 1) goto error;

    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->version),               sizeof(nodesystemheader->version)               );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->is_little_endian),      sizeof(nodesystemheader->is_little_endian)      );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->max_node_flags_size),   sizeof(nodesystemheader->max_node_flags_size)   );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->max_node_data_size),    sizeof(nodesystemheader->max_node_data_size)    );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->node_size),             sizeof(nodesystemheader->node_size)             );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->metadata_size),         sizeof(nodesystemheader->metadata_size)         );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, &(nodesystemheader->end_node_index),        sizeof(nodesystemheader->end_node_index)        );
    if (ret != 1) goto error;
    ret = EVP_DigestUpdate(ctx, nodesystemheader->metadata,                 nodesystemheader->metadata_size                 );
    if (ret != 1) goto error;

    ret = EVP_DigestFinal_ex(ctx, buffer, &length);
    if (ret != 1) goto error;

    memcpy(dst, buffer, GALNS_HASH_SIZE);

    /* CLEANUP */

    EVP_MD_CTX_free(ctx);

    /* RETURN IF SUCCESS */

    return length;

    /* ERROR */

    error:;

    if (ctx) EVP_MD_CTX_free(ctx);

    return -4; // -4 means failed to digest
}

GALNS_Nodesystem *GALNS_CreateNodesystem(
    const GALNS_IOInterface *io_stream,
    const GALNS_MutexInterface *mutex_interface,
    const char *filename,
    size16_t node_data_size,
    size16_t node_flags_size,
    size16_t node_hash_size,
    size16_t metadata_size
)
{
    if (!io_stream) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: io_stream is NULL", NULL);
    if (!mutex_interface) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: mutex_interface is NULL", NULL);
    if (!filename) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: filename is NULL", NULL);

    /* INIT */

    GALNS_Nodesystem *nodesystem = NULL;
    void *metadata = NULL;
    void *bin = NULL;
    size_t bin_size = _GALNS_Internal_GetNodesystemHeaderSize();

    /* CODE */

    if (io_stream->open(filename, GALNS_IO_OPENMODE_NEW) < 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to open IO stream", error);

    nodesystem = malloc(sizeof(GALNS_Nodesystem));
    if (!nodesystem) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to malloc Nodesystem", error);

    metadata = calloc(sizeof(unsigned char), metadata_size);
    if (!metadata) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to calloc metadata", error);

    bin = calloc(sizeof(unsigned char), bin_size);
    if (!bin) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to calloc binary object", error);

    nodesystem->io_stream = *io_stream;
    nodesystem->mutex_interface = *mutex_interface;

    nodesystem->mutexes.nodestream_set_eof_ops = mutex_interface->create();
    if (nodesystem->mutexes.nodestream_set_eof_ops == GALNS_NULL_MUTEX_INTERFACE_TYPE) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to create mutex", error);

    nodesystem->header.version.major = GALNS_VERSION_MAJOR;
    nodesystem->header.version.minor = GALNS_VERSION_MINOR;
    nodesystem->header.version.patch = GALNS_VERSION_PATCH;
    nodesystem->header.is_little_endian = GALNS_IsLittleEndian();
    nodesystem->header.max_node_flags_size = node_flags_size;
    nodesystem->header.max_node_data_size = node_data_size;
    nodesystem->header.max_node_hash_size = node_hash_size;
    nodesystem->header.node_size = _GALNS_Internal_GetNodeConfigSize(nodesystem);
    nodesystem->header.metadata_size = metadata_size;
    nodesystem->header.end_node_index = 0;
    nodesystem->header.metadata = metadata;
    nodesystem->eof_offset = GALNS_INTERNAL_MAX_NODESYSTEM_HEADER;

    if (__GALNS_Internal_HashNodesystemHeader(nodesystem->header.header_hash, &(nodesystem->header)) <= 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to hash Nodesystem header", error);

    __GALNS_Internal_ConvertNodesystemHeader2Bin(bin, nodesystem);

    if (io_stream->write(0, bin, bin_size) < 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to write Nodesystem header", error);

    if (io_stream->set_eof(nodesystem->eof_offset) < 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to set EOF", error);

    /* CLEANUP */

    free(bin);

    /* RETURN IF SUCCESS */

    return nodesystem;

    /* ERROR */

    error:;

    if (nodesystem) free(nodesystem);
    if (metadata) free(metadata);
    if (bin) free(bin);

    return NULL;
}

GALNS_Nodesystem *GALNS_LoadNodesystem(
    const GALNS_IOInterface *io_stream,
    const GALNS_MutexInterface *mutex_interface,
    const char *filename,
    size16_t *dst_node_data_size,
    size16_t *dst_node_flags_size,
    size16_t *dst_node_hash_size,
    size16_t *dst_metadata_size
)
{
    if (!io_stream) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: io_stream is NULL", NULL);
    if (!mutex_interface) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: mutex_interface is NULL", NULL);
    if (!filename) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: filename is NULL", NULL);

    /* INIT */

    GALNS_Nodesystem *nodesystem = NULL;
    void *metadata = NULL;
    void *bin = NULL;
    size16_t bin_size = _GALNS_Internal_GetNodesystemHeaderSize();
    unsigned char *header_hash_verify = NULL;

    /* CODE */

    if (io_stream->open(filename, GALNS_IO_OPENMODE_LOAD) < 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to open IO stream", error);

    nodesystem = malloc(sizeof(GALNS_Nodesystem));
    if (!nodesystem) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to malloc nodesystem", error);

    metadata = malloc(GALNS_MAX_NODESYSTEM_METADATA_SIZE);
    if (!metadata) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to malloc metadata", error);

    bin = calloc(sizeof(unsigned char), bin_size);
    if (!bin) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to calloc binary object", error);

    header_hash_verify = malloc(GALNS_HASH_SIZE);
    if (!header_hash_verify) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to malloc hash to verify", error);

    if (io_stream->read(0, bin, bin_size) < 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to read Nodesystem header", error);

    nodesystem->io_stream = *io_stream;
    nodesystem->mutex_interface = *mutex_interface;

    nodesystem->mutexes.nodestream_set_eof_ops = mutex_interface->create();
    if (nodesystem->mutexes.nodestream_set_eof_ops == GALNS_NULL_MUTEX_INTERFACE_TYPE) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to create mutex", error);

    nodesystem->header.metadata = metadata;

    __GALNS_Internal_ConvertBin2NodesystemHeader(nodesystem, bin);

    if (nodesystem->header.metadata_size < GALNS_MAX_NODESYSTEM_METADATA_SIZE)
    {
        void *metadata_realloc = realloc(metadata, nodesystem->header.metadata_size);
        if (metadata_realloc)
        {
            metadata = metadata_realloc;
            nodesystem->header.metadata = metadata_realloc;
        }
        else GALNS_INTERNAL_DEBUG("Failed to realloc metadata");
    }

    if (__GALNS_Internal_HashNodesystemHeader(header_hash_verify, &(nodesystem->header)) <= 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to hash Nodesystem header", error);

    if (memcmp(nodesystem->header.header_hash, header_hash_verify, GALNS_HASH_SIZE) != 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to verify Nodesystem header", error);

    if (dst_node_data_size) *dst_node_data_size = nodesystem->header.max_node_data_size;
    if (dst_node_flags_size) *dst_node_flags_size = nodesystem->header.max_node_flags_size;
    if (dst_node_hash_size) *dst_node_hash_size = nodesystem->header.max_node_hash_size;
    if (dst_metadata_size) *dst_metadata_size = nodesystem->header.metadata_size;

    nodesystem->eof_offset = GALNS_MAX_NODESYSTEM_METADATA_SIZE + (nodesystem->header.node_size * nodesystem->header.end_node_index);

    /* CLEANUP */

    free(bin);
    free(header_hash_verify);

    /* RETURN IF SUCCESS */

    return nodesystem;

    /* ERROR */

    error:;

    if (nodesystem) free(nodesystem);
    if (metadata) free(metadata);
    if (bin) free(bin);
    if (header_hash_verify) free(header_hash_verify);

    return NULL;
}

GALNS_NodeIndexOrError GALNS_GetEndNodeIndex(GALNS_Nodesystem *nodesystem)
{
    if (!nodesystem) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: nodesystem is NULL", -1);

    return nodesystem->header.end_node_index;
}

void *GALNS_GetNodesystemMetadata(GALNS_Nodesystem *nodesystem)
{
    if (!nodesystem) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: nodesystem is NULL", NULL);
    if (!(nodesystem->header.metadata)) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: metadata in nodesystem is NULL", NULL);

    return nodesystem->header.metadata;
}

int GALNS_SyncNodeHeader(GALNS_Nodesystem *nodesystem)
{
    if (!nodesystem) GALNS_INTERNAL_DEBUG_ERROR_RETURN("Invalid argument: nodesystem is NULL", -1);

    /* INIT */

    void *bin = NULL;
    size_t header_size = _GALNS_Internal_GetNodesystemHeaderSize();

    /* CODE */

    bin = malloc(header_size);
    if (!bin) GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to malloc binary object", error);

    if (__GALNS_Internal_HashNodesystemHeader(nodesystem->header.header_hash, &(nodesystem->header)) <= 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to hash Nodesystem header", error);

    __GALNS_Internal_ConvertNodesystemHeader2Bin(bin, nodesystem);

    if (nodesystem->io_stream.write(0, bin, header_size) < 0)
        GALNS_INTERNAL_DEBUG_ERROR_GOTO("Failed to write Node Header to IO", error);

    /* CLEANUP */

    free(bin);

    /* RETURN IF SUCCESS */

    return 0;

    /* ERROR */

    error:;

    if (bin) free(bin);

    return -100;
}

void GALNS_ReleaseNodesystem(GALNS_Nodesystem *nodesystem)
{
    if (!nodesystem) return;

    nodesystem->io_stream.close();

    free(nodesystem);
    free(nodesystem->header.metadata);

    nodesystem->mutex_interface.destroy(nodesystem->mutexes.nodestream_set_eof_ops);
}