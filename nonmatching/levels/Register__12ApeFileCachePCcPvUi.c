/* FE.REL 0x0A2998, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0A29D5 (184 bytes linked). Recover the original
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

extern struct ApeFileCacheItem *Find__12ApeFileCachePCcPUi(const char *path, unsigned int *index);
extern struct ApeFileCache *getInst__12ApeFileCache(void);
extern void Strcpy__9ApeStringPcPCc(char *destination, const char *source);
extern int Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem(
    struct ApeFileCache *cache, const struct ApeFileCacheItem *item);

struct ApeFileCacheItem *Register__12ApeFileCachePCcPvUi(const char *path, void *data, unsigned int size)
{
    struct ApeFileCacheItem item;
    unsigned int index;
    struct ApeFileCache *cache;

    if (Find__12ApeFileCachePCcPUi(path, &index) == 0) {
        cache = getInst__12ApeFileCache();
        Strcpy__9ApeStringPcPCc(item.path, path);
        item.data = data;
        item.size = size;
        Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem(cache, &item);
        cache = getInst__12ApeFileCache();
        index = cache->count - 1;
    } else {
        cache = getInst__12ApeFileCache();
    }
    return &cache->items[index];
}
