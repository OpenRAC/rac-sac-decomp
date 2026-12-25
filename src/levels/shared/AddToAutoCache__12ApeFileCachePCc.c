/* AddToAutoCache__12ApeFileCachePCc -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a copy of a file name or pattern to the list of files cached automatically.
 * The index that the append returns is not used.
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

extern char *Strdup__9ApeStringPCc(const char *s);
extern ApeFileCache *getInst__12ApeFileCache(void);
extern int Append__t9ApeTArray1ZPCcRCPCc(ApeTArray *self, const char *const *item);

void AddToAutoCache__12ApeFileCachePCc(const char *name)
{
    const char *copy = Strdup__9ApeStringPCc(name);

    Append__t9ApeTArray1ZPCcRCPCc(&getInst__12ApeFileCache()->autoNames, &copy);
}
