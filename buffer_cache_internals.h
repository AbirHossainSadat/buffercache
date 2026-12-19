#ifndef BUFFER_CACHE_INTERNALS_H
#define BUFFER_CACHE_INTERNALS_H

#include "buffer_cache_types.h"

/* --- Hash Queue Operations --- */

/**
 * Computes the hash bucket index for a given file and block ID.
 */
size_t hash_func(file_id_t file_id, block_id_t block_id, size_t num_buckets);

/**
 * Searches a hash queue for a specific block.
 * @return Pointer to buffer header if found, or NULL if cache miss.
 */
buffer_header_t* hash_queue_find(buffer_cache_t *cache, file_id_t file_id, block_id_t block_id);

/**
 * Inserts a buffer header into its designated hash queue.
 */
void hash_queue_insert(buffer_cache_t *cache, buffer_header_t *buf);

/**
 * Removes a buffer header from its current hash queue.
 */
void hash_queue_remove(buffer_cache_t *cache, buffer_header_t *buf);


/* --- Free List Operations --- */

/**
 * Pops an unassigned buffer header from the Free List.
 * @return Pointer to buffer header, or NULL if Free List is empty.
 */
buffer_header_t* free_list_pop(buffer_cache_t *cache);

/**
 * Pushes a invalidated/cleared buffer header back onto the Free List.
 */
void free_list_push(buffer_cache_t *cache, buffer_header_t *buf);

void free_list_remove(buffer_cache_t *cache, buffer_header_t *buf);

#endif /* BUFFER_CACHE_INTERNALS_H */