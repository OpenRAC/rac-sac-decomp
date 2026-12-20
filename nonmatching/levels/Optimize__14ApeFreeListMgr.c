/* Optimize__14ApeFreeListMgr -- 108 bytes. FE.REL 0x09A738 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 3 of 27 words differ.
 * Control flow, loop shape and calls match retail. In the loop, the table
 * base pointer and the scaled index are held in swapped temporaries (retail
 * loads the base into v0 and the shifted index into v1; the attempt does
 * the reverse), and the reload in the loop-back branch's delay slot mirrors
 * that. This is a register allocation mismatch in the indexed load.
 *
 * Fetches the manager's free-list table and runs the per-list optimize
 * routine on every entry, walking from the last entry down to the first.
 *
 * Reopen with the loop written as a for loop with a decrementing counter,
 * or with the element fetched through pointer arithmetic or a
 * post-decrement index, since each changes the order in which the compiler
 * creates the base and index temporaries.
 */
typedef struct ApeFLList {
    void **items;               /* 0x00 */
    unsigned short count;       /* 0x04 */
} ApeFLList;

typedef struct ApeFreeListMgr ApeFreeListMgr;

extern ApeFLList *GetFLList__14ApeFreeListMgr(ApeFreeListMgr *self);
extern void Optimize__11ApeFreeList(void *list);

void Optimize__14ApeFreeListMgr(ApeFreeListMgr *self)
{
    ApeFLList *fl = GetFLList__14ApeFreeListMgr(self);
    int i;

    i = fl->count;
    i = i - 1;
    while (i != -1) {
        Optimize__11ApeFreeList(fl->items[i]);
        i = i - 1;
    }
}
