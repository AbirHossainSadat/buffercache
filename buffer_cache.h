#ifndef BUFFER_CACHE_H
#define BUFFER_CACHE_H

#include "buffer_cache_types.h"

/**
 * Initializes the buffer cache memory pool, hash table, free list, and LRU list.
 * 
 * @param num_buffers Total number of buffer slots to allocate.
 * @param num_buckets Number of hash buckets (ideally a prime or power of 2 > num_buffers).
 * @param block_size  Size of individual data blocks in bytes.
 * @return Pointer to initialized buffer cache control structure, or NULL on failure.
 */
buffer_cache_t* buffer_cache_init(size_t num_buffers, size_t num_buckets, size_t block_size);

/**
 * Destroys the buffer cache, freeing all allocated heap memory.
 *
 * @param cache Pointer to the buffer cache.
 */
void buffer_cache_destroy(buffer_cache_t *cache);

/**
 * Acquires a buffer for a given file and block ID.
 * Performs a hash lookup. If cache hit, pins and returns it.
 * If cache miss, evicts via LRU or pops from Free List, reads block from disk, pins and returns it.
 *
 * @param cache    Pointer to the buffer cache.
 * @param file_id  File identifier.
 * @param block_id Block number within the file.
 * @return Pointer to the pinned buffer header, or NULL on read failure.
 */
buffer_header_t* buffer_read(buffer_cache_t *cache, file_id_t file_id, block_id_t block_id);

/**
 * Releases (unpins) a buffer after a process completes work on it.
 * 
 * @param cache  Pointer to the buffer cache.
 * @param buf    Pointer to the buffer header to release.
 * @param dirty  Set to true if data was modified while pinned.
 */
void buffer_release(buffer_cache_t *cache, buffer_header_t *buf, bool dirty);

/**
 * Forces a writeback of a dirty buffer to disk without evicting it.
 *
 * @param cache Pointer to the buffer cache.
 * @param buf   Pointer to the buffer header to flush.
 * @return true on success, false on I/O error.
 */
bool buffer_flush(buffer_cache_t *cache, buffer_header_t *buf);

/**
 * Flushes all dirty buffers in the cache to disk.
 *
 * @param cache Pointer to the buffer cache.
 * @return Number of buffers successfully written.
 */
size_t buffer_flush_all(buffer_cache_t *cache);

#endif /* BUFFER_CACHE_H */