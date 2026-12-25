/* Dump__14ApeFreeListMgr -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs one line for each free list, with its memory and block counts, then the
 * memory of all of them.
 */

typedef struct ApeLListNode {
    struct ApeLListNode *next;              /* 0x00 */
    struct ApeLListNode *previous;          /* 0x04 */
} ApeLListNode;

typedef struct ApeLList {
    ApeLListNode *head;                     /* 0x00 */
    ApeLListNode *tail;                     /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList chunks;                        /* 0x18 */
    void *allocator;                        /* 0x24 */
    int unk_28;                             /* 0x28 */
    int unk_2C;                             /* 0x2C */
    int unk_30;                             /* 0x30 */
    const char *name;                       /* 0x34 */
} ApeFreeList;

typedef struct ApeFreeListArray {
    ApeFreeList **items;                    /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ApeFreeListArray;

extern ApeFreeListArray *GetFLList__14ApeFreeListMgr(void);
extern int GetAllocSize__C11ApeFreeList(const ApeFreeList *self);
extern int GetNumFree__C11ApeFreeList(const ApeFreeList *self);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern const char D_FE_0012FD48[];          /* "Dump free lists\n" */
extern const char D_FE_0012FD60[];          /* the column titles */
extern const char D_FE_0012FDA8[];          /* "%6d" */
extern const char D_FE_0012FDB0[];          /* ",     %6d" */
extern const char D_FE_0012FDC0[];          /* ",      %4d" */
extern const char D_FE_0012FDD0[];          /* ",     %4d" */
extern const char D_FE_0012FDE0[];          /* ",    %4d" */
extern const char D_FE_0012FDF0[];          /* ", %s\n" */
extern const char D_FE_0012FDF8[];          /* "TotalMem - %6d\n" */

static __inline__ ApeFreeList **At(ApeFreeListArray *array, int index)
{
    return &array->items[index];
}

static __inline__ int GetNumUsed(const ApeFreeList *self)
{
    return self->used.count;
}

void Dump__14ApeFreeListMgr(void)
{
    int total = 0;
    ApeFreeListArray *lists;
    int i;

    Printf__6ApeLogPCce(D_FE_0012FD48);
    lists = GetFLList__14ApeFreeListMgr();
    i = lists->count;
    Printf__6ApeLogPCce(D_FE_0012FD60);
    while (--i != -1) {
        ApeFreeList *list = *At(lists, i);
        int memory = GetAllocSize__C11ApeFreeList(list) * (GetNumUsed(list) + GetNumFree__C11ApeFreeList(list));
        int freeMemory = GetAllocSize__C11ApeFreeList(list) * GetNumFree__C11ApeFreeList(list);

        total += memory;
        Printf__6ApeLogPCce(D_FE_0012FDA8, memory);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDB0, freeMemory);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDC0, GetAllocSize__C11ApeFreeList(list));
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDD0, GetNumUsed(list));
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDE0, GetNumFree__C11ApeFreeList(list));
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDE0, list->unk_2C);
        Printf_NoIndent__6ApeLogPCce(D_FE_0012FDF0, list->name);
    }
    Printf__6ApeLogPCce(D_FE_0012FDF8, total);
}
