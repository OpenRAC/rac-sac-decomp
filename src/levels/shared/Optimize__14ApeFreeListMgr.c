/* Optimize__14ApeFreeListMgr -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Optimizes every free list of the manager, from the last one to the first.
 */

typedef struct ApeFLList {
    void **items;               /* 0x00 */
    unsigned short count;       /* 0x04 */
} ApeFLList;

typedef struct ApeFreeListMgr ApeFreeListMgr;

extern ApeFLList *GetFLList__14ApeFreeListMgr(ApeFreeListMgr *self);
extern void Optimize__11ApeFreeList(void *list);

static __inline__ void **At(ApeFLList *list, int i)
{
    return &list->items[i];
}

void Optimize__14ApeFreeListMgr(ApeFreeListMgr *self)
{
    ApeFLList *fl = GetFLList__14ApeFreeListMgr(self);
    int i;

    i = fl->count;
    i = i - 1;
    while (i != -1) {
        Optimize__11ApeFreeList(*At(fl, i));
        i = i - 1;
    }
}
