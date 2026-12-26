/* Returns the cache of files kept in memory, creating it on first use. */
typedef struct ApeArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int size : 30;         /* 0x08 */
    unsigned int clear : 1;
    unsigned int unk_08_31 : 1;
    unsigned short elementSize;     /* 0x0C */
    void *allocator;                /* 0x10 */
} ApeArray;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArray *self, unsigned int capacity, void *allocator, int fixed);
extern int atexit(void (*function)(void));

typedef struct ApeFileCache {
    ApeArray items;                 /* 0x00 */
    ApeArray autoCache;             /* 0x14 */
} ApeFileCache;

extern void func_FE_0A1C00(void);
extern int D_FE_00229000;
/* The one cache, a static object of the function. */
extern ApeFileCache ramCache __asm__("_Q212ApeFileCache25getInst__12ApeFileCache.0$s_ramCache");

static __inline__ void ConstructArray(ApeArray *array, int elementSize, unsigned int capacity)
{
    array->items = 0;array->count = 0;
    array->capacity = 0;
    array->size = 0;array->clear = 0;array->unk_08_31 = 0;
    array->allocator = 0;array->elementSize = elementSize;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array, capacity, 0, 0);
}

ApeFileCache *getInst__12ApeFileCache(void)
{
    if (D_FE_00229000 == 0) {
        ConstructArray(&ramCache.items, 0x108, 0x10);
        ConstructArray(&ramCache.autoCache, 4, 8);
        D_FE_00229000 = 1;
        atexit(func_FE_0A1C00);
    }
    return &ramCache;
}
