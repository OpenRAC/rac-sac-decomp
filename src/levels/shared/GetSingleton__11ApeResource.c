/* GetSingleton__11ApeResource -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the list of all resources. The first call creates the list and registers its destruction.
 */

typedef struct ApeAllocator ApeAllocator;

/* Growing array: its items, how many there are and fit, and how it grows. */
typedef struct ApeArrayBase {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int growSize : 30;     /* 0x08 */
    unsigned int clear : 1;
    unsigned int flag : 1;
    unsigned short itemSize;        /* 0x0C */
    ApeAllocator *allocator;        /* 0x10 */
} ApeArrayBase;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count,
                                                     ApeAllocator *allocator, int clear);

extern int atexit(void (*function)(void));

/* Destroys the list. */
extern void func_FE_099D48(void);

/* The list exists. */
extern int D_FE_00226FB8;

extern ApeArrayBase _Q211ApeResource29GetSingleton__11ApeResource$0singleton;

static __inline__ void InitArray(ApeArrayBase *array, unsigned int itemSize)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->growSize = 0;
    array->clear = 0;
    array->flag = 0;
    array->allocator = 0;
    array->itemSize = itemSize;
}

ApeArrayBase *GetSingleton__11ApeResource(void)
{
    if (D_FE_00226FB8 == 0) {
        InitArray(&_Q211ApeResource29GetSingleton__11ApeResource$0singleton, sizeof(void *));
        Create__12ApeArrayBaseUiP12ApeAllocatorb(
            &_Q211ApeResource29GetSingleton__11ApeResource$0singleton, 0x200, 0, 0);
        D_FE_00226FB8 = 1;
        atexit(func_FE_099D48);
    }
    return &_Q211ApeResource29GetSingleton__11ApeResource$0singleton;
}
