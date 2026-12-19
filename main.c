#include <stdio.h>
#include <string.h>
#include "buffer_cache.h"

int main(void) {
    buffer_cache_t *cache = buffer_cache_init(2, 5, 64);
    if (cache == NULL) {
        printf("Failed to initialize buffer cache.\n");
        return 1;
    }
    printf("1. Cache initialized (2 buffers, 64 bytes each)\n\n");

    printf("2. First read (Cache Miss -> reads from disk):\n");
    buffer_header_t *buf = buffer_read(cache, 1, 0);
    printf("   Got from cache: \"%s\" (touch_count=%u)\n\n",
           (char *)buf->data, buf->touch_count);

    printf("3. Modifying data in cache & releasing as dirty...\n\n");
    snprintf((char *)buf->data, cache->block_size, "Updated Data in Cache!");
    buffer_release(cache, buf, true);

    printf("4. Second read of same block (Cache Hit -> no disk read!):\n");
    buf = buffer_read(cache, 1, 0);
    printf("   Got from cache: \"%s\" (touch_count=%u)\n\n",
           (char *)buf->data, buf->touch_count);
    buffer_release(cache, buf, false);

    printf("5. Flushing dirty blocks back to disk:\n");
    size_t flushed = buffer_flush_all(cache);
    printf("   Flushed %lu dirty block(s).\n\n", (unsigned long)flushed);

    buffer_cache_destroy(cache);
    printf("6. Cache destroyed.\n");
    return 0;
}
