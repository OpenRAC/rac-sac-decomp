/* Register__12ApeFileCachePCcPvUi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the cache entry of a file, adding a new one for it with the given data
 * and size when the file is not cached yet.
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

extern struct ApeFileCacheItem *Find__12ApeFileCachePCcPUi(const char *path, unsigned int *index);
extern struct ApeFileCache *getInst__12ApeFileCache(void);
extern char *Strcpy__9ApeStringPcPCc(char *destination, const char *source);
extern int Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem(
    struct ApeFileCache *cache, const struct ApeFileCacheItem *item);

static __inline__ struct ApeFileCacheItem *At(struct ApeFileCache *cache, unsigned int i)
{
    return &cache->items[i];
}

static __inline__ struct ApeFileCacheItem *Last(struct ApeFileCache *cache)
{
    return At(cache, cache->count - 1);
}

struct ApeFileCacheItem *Register__12ApeFileCachePCcPvUi(const char *path, void *data, unsigned int size)
{
    struct ApeFileCacheItem item;
    unsigned int index;
    struct ApeFileCache *cache;

    if (Find__12ApeFileCachePCcPUi(path, &index) != 0) {
        return At(getInst__12ApeFileCache(), index);
    }
    cache = getInst__12ApeFileCache();
    Strcpy__9ApeStringPcPCc(item.path, path);
    item.data = data;
    item.size = size;
    Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem(cache, &item);
    return Last(getInst__12ApeFileCache());
}

