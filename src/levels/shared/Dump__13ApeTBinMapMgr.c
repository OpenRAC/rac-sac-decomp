/* Dump__13ApeTBinMapMgr -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs one line for each sorted map, with its memory and entry counts, then the memory of
 * all of them.
 *
 * The memory of one map gets a first value of 0 before the loop that no path reads: the compiler
 * removes it, and only the form of the multiplication (the product goes through the LO register)
 * shows it.
 */

typedef struct ApeTBinMapBase {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short itemSize;                /* 0x04 */
    void *allocator;                        /* 0x08 */
    const char *name;                       /* 0x0C */
} ApeTBinMapBase;

typedef struct ApeTBinMapArray {
    ApeTBinMapBase **items;                 /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ApeTBinMapArray;

extern ApeTBinMapArray *GetFLList__13ApeTBinMapMgr(void);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern const char D_FE_0012FE08[];              /* "Dump ApeTBinMaps\n" */
extern const char D_FE_0012FE20[];              /* the column titles */
extern const char D_FE_0012FE60[];              /* "  %6d" */
extern const char D_FE_0012FE68[];              /* ",  %6d" */
extern const char D_FE_0012FDD0[];              /* ",    %4d" */
extern const char D_FE_0012FDC0[];              /* ",     %4d" */
extern const char D_FE_0012FDE0[];              /* ",   %4d" */
extern const char D_FE_0012FE70[];              /* ", %s\n" */
extern const char D_FE_0012FDF8[];              /* "TotalMem - %6d\n" */

static __inline__ ApeTBinMapBase **At(ApeTBinMapArray *array, int index)
{
    return &array->items[index];
}
/* Returns the bytes of all entries, used or not; unused gets the bytes of the free ones. */
static __inline__ int GetMemory(const ApeTBinMapBase *self, int *unused)
{
    int itemSize = self->itemSize;
    int memory = self->capacity * itemSize;

    *unused = itemSize * (self->capacity - self->count);
    return memory;
}

void Dump__13ApeTBinMapMgr(void)
{
    int total = 0;
    int memory = 0;
    int unused;
    ApeTBinMapArray *maps;
    int i;

    Printf__6ApeLogPCce(D_FE_0012FE08);
    maps = GetFLList__13ApeTBinMapMgr();
    i = maps->count;
    Printf__6ApeLogPCce(D_FE_0012FE20);
    while (--i != -1) {
        ApeTBinMapBase *map = *At(maps, i);

        memory = GetMemory(map, &unused);
        total += memory;
        Printf__6ApeLogPCce(D_FE_0012FE60, memory);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FE68, unused);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDD0, map->itemSize);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDC0, map->count);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDE0, map->capacity - map->count);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FE70, map->name);
    }
    Printf__6ApeLogPCce(D_FE_0012FDF8, total);
}
