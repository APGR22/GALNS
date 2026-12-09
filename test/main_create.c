#include "main.h"

typedef struct thr_CreateNode_arg_t
{
    GALNS_Nodesystem *nodesystem;
    GALNS_NodeIndex dst_node_index;
} thr_CreateNode_arg_t;

void *thr_CreateNode(void *v_arg)
{
    thr_CreateNode_arg_t *arg = v_arg;

    arg->dst_node_index = GALNS_CreateNode(arg->nodesystem, true);

    printf("thr node index:  %d\n", arg->dst_node_index);

    return NULL;
}

#define CREATENODES_COUNT 10

typedef struct thr_CreateNodes_arg_t
{
    GALNS_Nodesystem *nodesystem;
    uint64_t index;
    uint32_t count;
    int64_t dst_rst_count;
    GALNS_NodeIndex dst_first_node_index;
} thr_CreateNodes_arg_t;

void *thr_CreateNodes(void *v_arg)
{
    thr_CreateNodes_arg_t *arg = v_arg;

    arg->dst_rst_count = GALNS_CreateNodes(arg->nodesystem, arg->count, &(arg->dst_first_node_index), true);

    printf("--- run thr %llu\n", arg->index);

    return NULL;
}

int main()
{
    puts("LOG: Init");
    GALNS_Init();

    puts("LOG: Set Error Test");
    GALNS_SetErrorMsg("Error berhasil!");
    printf("Test: %s\n", GALNS_GetErrorMsg());

    puts("LOG: Create IO Interface");
    GALNS_IOInterface io_stream;
    io_stream.open = _io_open;
    io_stream.read = _io_read;
    io_stream.write = _io_write;
    io_stream.size = _io_size;
    io_stream.set_eof = _io_set_eof;
    io_stream.close = _io_close;

    puts("LOG: Create Mutex Interface");
    GALNS_MutexInterface mutex_interface;
    mutex_interface.create = _mutex_create;
    mutex_interface.lock = _mutex_lock;
    mutex_interface.unlock = _mutex_unlock;
    mutex_interface.destroy = _mutex_destroy;

    puts("LOG: Create Nodesystem");
    GALNS_Nodesystem *nodesystem = GALNS_CreateNodesystem(
        &io_stream,
        &mutex_interface,
        ".dumptest/test.galns",
        DATA_ALLOC_SIZE,
        FLAGS_SIZE,
        HASH_SIZE,
        HEADER_METADATA_SIZE
    );
    if (!nodesystem)
    {
#ifdef GALNS_PLATFORM_WINDOWS
        printf("ERROR: %s (%d)\n", GALNS_GetErrorMsg(), GetLastError());
#elif defined(GALNS_PLATFORM_LINUX)
        printf("ERROR: %s (%d)\n", GALNS_GetErrorMsg(), strerror(errno));
#endif

        GALNS_Quit();
        return -1;
    }

    puts("LOG: Get Nodesystem Metadata");
    unsigned char *metadata = GALNS_GetNodesystemMetadata(nodesystem);
    if (!metadata)
    {
        printf("ERROR: %s\n", GALNS_GetErrorMsg());

        GALNS_Quit();
        return -1;
    }

    puts("LOG: Write to Nodesystem Metadata");
    for (uint16_t index = 0; index < HEADER_METADATA_SIZE; index++)
    {
        metadata[index] = index % 256;
    }

    puts("LOG: Create Node per threads");
    pthread_t thrs_createnode[10];
    thr_CreateNode_arg_t thr_args_createnode[sizeof(thrs_createnode) / sizeof(pthread_t)];

    puts("---");
    for (uint64_t index = 0; index < sizeof(thrs_createnode) / sizeof(pthread_t); index++)
    {
        thr_args_createnode[index].nodesystem = nodesystem;
        pthread_create(&thrs_createnode[index], NULL, thr_CreateNode, &thr_args_createnode[index]);
    }
    for (uint64_t index = 0; index < sizeof(thrs_createnode) / sizeof(pthread_t); index++)
    {
        pthread_join(thrs_createnode[index], NULL);
    }
    puts("---");

    puts("LOG: Create Nodes per threads");
    pthread_t thrs_createnodes[2];
    thr_CreateNodes_arg_t thr_args_createnodes[sizeof(thrs_createnodes) / sizeof(pthread_t)];

    puts("---");
    for (uint64_t index = 0; index < sizeof(thrs_createnodes) / sizeof(pthread_t); index++)
    {
        thr_args_createnodes[index].nodesystem = nodesystem;
        thr_args_createnodes[index].count = CREATENODES_COUNT;
        thr_args_createnodes[index].index = index;

        pthread_create(&thrs_createnodes[index], NULL, thr_CreateNodes, &thr_args_createnodes[index]);
    }
    for (uint64_t index = 0; index < sizeof(thrs_createnodes) / sizeof(pthread_t); index++)
    {
        pthread_join(thrs_createnodes[index], NULL);
    }
    puts("---");

    puts("---");
    for (uint64_t index = 0; index < sizeof(thr_args_createnodes) / sizeof(thr_CreateNodes_arg_t); index++)
    {
        printf("thr [%llu] count: %d\n", thr_args_createnodes[index].index, thr_args_createnodes[index].dst_rst_count);
        puts("|---");
        for (uint64_t index_child = 0; index_child < thr_args_createnodes[index].dst_rst_count; index_child++)
        {
            printf("node index %u\n", thr_args_createnodes[index].dst_first_node_index + index_child);
        }
        puts("|---");
    }
    puts("---");

    puts("LOG: Create Node without multithreads");
    printf("--- get node index: %u\n", GALNS_CreateNode(nodesystem, false));

    puts("LOG: Create Nodes without multithreads");
    GALNS_NodeIndex createnodes_first;
    int64_t createnodes_count = GALNS_CreateNodes(nodesystem, CREATENODES_COUNT, &createnodes_first, false);
    puts("---\nget node indexes");
    for (uint64_t index = 0; index < createnodes_count; index++)
    {
        printf("[%llu]: %u\n", index, createnodes_first + index);
    }
    puts("---");

    puts("LOG: Get End Node Index");
    printf("--- end_node_index: %u\n", GALNS_GetEndNodeIndex(nodesystem));

    puts("LOG: Open Node 0");
    GALNS_Nodestream *node0 = GALNS_OpenNode(nodesystem, 0);
    if (!node0)
    {
        printf("ERROR: %s\n", GALNS_GetErrorMsg());

        GALNS_Quit();
        return -1;
    }

    puts("LOG: Setup Node 0 Config");
    GALNS_NodeConfig node0_config;
    memset(&node0_config, 0, sizeof(node0_config));

    node0_config.flags = malloc(FLAGS_SIZE);
    if (!(node0_config.flags))
    {
        puts("ERROR: Failed to malloc flags\n");

        GALNS_Quit();
        return -1;
    }
    node0_config.data = malloc(DATA_ALLOC_SIZE);
    if (!(node0_config.data))
    {
        puts("ERROR: Failed to malloc data\n");

        GALNS_Quit();
        return -1;
    }
    node0_config.hash = malloc(HASH_SIZE);
    if (!(node0_config.hash))
    {
        puts("ERROR: Failed to malloc hash\n");

        GALNS_Quit();
        return -1;
    }

    puts("LOG: Set Prev Node 0 Alloc Index");
    node0_config.prev_node_alloc_index = GALNS_NULL_PREV_ALLOC_NODE_INDEX;

    puts("LOG: Set flags");
    uint32_t temp_hash = 1;
    memcpy(node0_config.flags, &temp_hash, FLAGS_SIZE);

    printf("--- data_size node 0: %u\n", node0_config.data_size);

    puts("LOG: Write random bytes to Node 0");
    node0_config.data_size = DATA_ALLOC_SIZE;
    for (uint64_t index = 0; index < node0_config.data_size; index++)
    {
        ((unsigned char *)node0_config.data)[index] = index % 256;
    }

    puts("LOG: Write Node 0 Hash (random bytes, not real hash)");
    for (uint64_t index = 0; index < HASH_SIZE; index++)
    {
        node0_config.hash[index] = index * 2 % 256;
    }

    puts("LOG: Set Next Node 0 Alloc Index");
    node0_config.next_node_alloc_index = 1;

    puts("LOG: Write Node 0 to IO");
    if (GALNS_WriteNodeConfig(node0, &node0_config) < 0)
    {
        printf("ERROR: %s\n", GALNS_GetErrorMsg());

        GALNS_Quit();
        return -1;
    }

    puts("LOG: Close Node 0");
    GALNS_CloseNode(node0);

    puts("LOG: Cleanup Node 0 Config");
    free(node0_config.flags);
    free(node0_config.data);
    free(node0_config.hash);

    puts("LOG: Sync Node Header to IO");
    if (GALNS_SyncNodeHeader(nodesystem) < 0)
    {
        printf("ERROR: %s\n", GALNS_GetErrorMsg());

        GALNS_Quit();
        return -1;
    }

    puts("LOG: Release Nodesystem");
    GALNS_ReleaseNodesystem(nodesystem);

    puts("LOG: Quit");
    GALNS_Quit();

    return 0;
}