/* func_00133208 -- 348 bytes.
 *
 * A function of the boot executable at 0x00133208; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up the memory of the module whose state D_001B7E50 points to. Returns
 * 32 when the circular list of the state is not empty, and 37 when the
 * arguments are not valid. With a block and a size (at least 256 and a
 * multiple of 256) the block is handed to func_00138BE0, whose result is
 * returned; the three memory functions are cleared when that result is 0.
 * Without them the three given functions are stored, or the built-in ones
 * when none is given.
 */

typedef struct Link {
    struct Link *next; /* 0x0 */
    struct Link *prev; /* 0x4 */
} Link;

typedef void *(*AllocFunc)(unsigned int size, unsigned int type);
typedef void *(*ReallocFunc)(void *block, unsigned int size, unsigned int type);
typedef void (*FreeFunc)(void *block, unsigned int type);

typedef struct {
    char pad_000[0x138];
    AllocFunc alloc;       /* 0x138 */
    ReallocFunc realloc;   /* 0x13C */
    FreeFunc free;         /* 0x140 */
} MemoryPool;

typedef struct {
    Link *list;            /* 0x00 */
    MemoryPool *pool;      /* 0x04 */
    char pad_08[0x1C];
    unsigned int flags;    /* 0x24 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_00138BE0(MemoryPool *pool, void *block, int size, int unit);
extern void *func_00138B20(unsigned int size, unsigned int type);
extern void *func_00138B40(void *block, unsigned int size, unsigned int type);
extern void func_00138B60(void *block, unsigned int type);

static __inline__ int IsEmpty(const Link *list)
{
    return list->next == list && list->prev == list;
}

static __inline__ void SetFunctions(MemoryPool *pool, AllocFunc alloc,
                                    ReallocFunc realloc, FreeFunc free)
{
    pool->alloc = alloc;
    pool->realloc = realloc;
    pool->free = free;
}

int func_00133208(void *block, int size, AllocFunc alloc, ReallocFunc realloc,
                  FreeFunc free, unsigned int flags)
{
    int result;

    if (!IsEmpty(D_001B7E50->list))
        return 32;
    if (size & 0xFF)
        return 37;
    D_001B7E50->flags = flags | 0x100000;

    if (size && block) {
        if (alloc || realloc || free)
            return 37;
        if (size < 256)
            return 37;
        result = func_00138BE0(D_001B7E50->pool, block, size, 256);
        if (!result)
            SetFunctions(D_001B7E50->pool, 0, 0, 0);
        return result;
    } else if (!block && !size) {
        if (alloc && realloc && free) {
            SetFunctions(D_001B7E50->pool, alloc, realloc, free);
        } else if (!alloc && !realloc && !free) {
            SetFunctions(D_001B7E50->pool, func_00138B20, func_00138B40,
                         func_00138B60);
        } else {
            return 37;
        }
    } else {
        return 37;
    }
    return 0;
}
