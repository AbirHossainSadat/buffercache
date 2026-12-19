#ifndef BUFFER_CACHE_TYPES_H
#define BUFFER_CACHE_TYPES_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

/* Custom types for block identifiers */
typedef uint32_t file_id_t;
typedef uint64_t block_id_t;

/* State flags for buffer status */
typedef enum {
    BUFFER_CLEAN   = 0,
    BUFFER_DIRTY   = 1,  /* Modified, needs writeback to disk */
    BUFFER_PINNED  = 2,  /* Currently in use by a thread/process */
    BUFFER_VALID   = 4   /* Contains valid data read from disk */
} buffer_flags_t;

/* Doubly-linked list node for internal queue management */
typedef struct list_node {
    struct list_node *prev;
    struct list_node *next;
} list_node_t;

/* Buffer Header Descriptor */
typedef struct buffer_header {
    /* Identifiers */
    file_id_t file_id;
    block_id_t block_id;

    /* Status & Locking */
    uint32_t flags;
    uint32_t pin_count;
    uint32_t touch_count;       /* Used for LRU/2Q aging logic */

    /* Payload */
    void *data;                 /* Pointer to actual data block payload in RAM */

    /* Embedded List Nodes (Allows node to exist on multiple lists concurrently) */
    list_node_t hash_node;      /* Hash Queue chain entry */
    list_node_t free_node;      /* Free list (Head = LRU, Tail = MRU) */
} buffer_header_t;

/* Hash Queue Bucket */
typedef struct hash_bucket {
    list_node_t head;           /* Sentinel node for doubly-linked hash chain */
} hash_bucket_t;

/* Main Buffer Cache Control Block */
typedef struct buffer_cache {
    size_t block_size;          /* Size of each data block in bytes (e.g., 4096 or 8192) */
    size_t num_buffers;         /* Total number of buffers in pool */
    size_t num_buckets;         /* Total number of hash buckets */

    buffer_header_t *headers;   /* Array of buffer headers */
    void *data_pool;            /* Contiguous memory pool for block data */

    hash_bucket_t *hash_table;  /* Array of hash buckets */
    list_node_t free_head;      /* Dummy node for Free list */
} buffer_cache_t;

#endif /* BUFFER_CACHE_TYPES_H */