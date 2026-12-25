/* IsAutoCachable__12ApeFileCachePCc -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a file is to be cached automatically: it matches a listed name, or
 * the extension of a listed five-character pattern.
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

extern ApeFileCache *getInst__12ApeFileCache(void);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strstr__9ApeStringPCcT1(const char *haystack, const char *needle);
extern int Strcasecmp__9ApeStringPCcT1(const char *a, const char *b);
extern const char *GetExtension__7ApeFilePCc(const char *name);
extern const char D_FE_00130358[];

static __inline__ const char **At(ApeTArray *array, int i)
{
    return &((const char **)array->items)[i];
}

int IsAutoCachable__12ApeFileCachePCc(const char *name)
{
    int i = getInst__12ApeFileCache()->autoNames.count;

    while (--i != -1) {
        const char **entry = At(&getInst__12ApeFileCache()->autoNames, i);

        if (Strlen__9ApeStringPCc(*entry) == 5 && Strstr__9ApeStringPCcT1(*entry, D_FE_00130358) == *entry) {
            const char *extension = GetExtension__7ApeFilePCc(*entry);

            if (Strcasecmp__9ApeStringPCcT1(extension, GetExtension__7ApeFilePCc(name)) == 0) {
                return 1;
            }
        } else if (Strcasecmp__9ApeStringPCcT1(*entry, name) == 0) {
            return 1;
        }
    }
    return 0;
}
