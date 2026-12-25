/* Unregister__12ApeFileCachePCc -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a file from the cache when it is there.
 */

typedef struct ApeTArray {
    void *items;                            /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    void *allocator;                        /* 0x08 */
    short itemSize;                         /* 0x0C */
    int flags;                              /* 0x10 */
} ApeTArray;

typedef struct ApeFileCache {
    ApeTArray files;                        /* 0x00 */
    ApeTArray autoNames;                    /* 0x14 */
} ApeFileCache;

extern void *Find__12ApeFileCachePCcPUi(const char *name, unsigned int *index);
extern ApeFileCache *getInst__12ApeFileCache(void);
extern void Delete__t9ApeTArray1Z16ApeFileCacheItemi(ApeTArray *self, int index);

void Unregister__12ApeFileCachePCc(const char *name)
{
    unsigned int index;

    if (Find__12ApeFileCachePCcPUi(name, &index) != 0) {
        Delete__t9ApeTArray1Z16ApeFileCacheItemi(&getInst__12ApeFileCache()->files, index);
    }
}
