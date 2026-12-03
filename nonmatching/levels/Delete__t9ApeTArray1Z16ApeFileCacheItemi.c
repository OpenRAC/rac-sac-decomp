/* FE.REL 0x0E9E60, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E9E70 (220 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct ApeFileCacheItem {
    char path[256];
    void *data;
    unsigned int size;
};

struct ApeFileCache {
    struct ApeFileCacheItem *items;
    unsigned short count;
};

void Delete__t9ApeTArray1Z16ApeFileCacheItemi(struct ApeFileCache *cache, int index)
{
    --cache->count;
    if (index != cache->count)
        cache->items[index] = cache->items[cache->count];
}
