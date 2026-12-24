/* func_L01_07CDA8 -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a page of 0x200 bytes to the free list of its pool. When the last page of its
 * block comes back, the pages of the block leave the list and its 0x1000-byte batch goes
 * back to the free batches of the particle system. The data of the page is then cleared.
 *
 * Adapted from rac-sac-decomp src/levels/shared/func_L01_07CF88.c.
 */

typedef struct PAR_Unit {
    struct PAR_Unit *next;          /* 0x00 */
    struct PAR_Unit *prev;          /* 0x04 */
    void *data;                     /* 0x08 */
    char pad_0C[4];
} PAR_Unit;

typedef struct PAR_Batch {
    PAR_Unit *owner;                /* 0x00 */
    PAR_Unit units[8];              /* 0x04 */
    struct PAR_Batch *next;         /* 0x84 */
    unsigned int used;              /* 0x88 */
} PAR_Batch;

typedef struct PAR_List {
    PAR_Unit *next;                 /* 0x00 */
    PAR_Unit *prev;                 /* 0x04 */
} PAR_List;

typedef struct PAR_PooledUnits {
    PAR_Batch *freeBatches;         /* 0x00 */
    PAR_List freeUnits;             /* 0x04 */
    PAR_Batch *batches;             /* 0x0C */
} PAR_PooledUnits;

typedef struct PAR_Pool {
    PAR_Unit *free;                 /* 0x00 */
} PAR_Pool;

extern PAR_Pool D_L01_003223D0;
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void FreePage(PAR_Unit *page)
{
    page->prev = D_L01_003223D0.free;
    D_L01_003223D0.free = page;
    memset(page->data, 0, 0x1000);
}

void func_L01_07CDA8(PAR_PooledUnits *pool, PAR_Unit *unit)
{
    PAR_List *list = &pool->freeUnits;
    PAR_Batch *batch;

    unit->next = (PAR_Unit *)list;
    unit->prev = list->prev;
    list->prev->next = unit;
    list->prev = unit;
    batch = &pool->batches[((unsigned int)unit - (unsigned int)pool->batches) / sizeof(PAR_Batch)];
    if (--batch->used == 0) {
        PAR_Unit *it = batch->units;
        PAR_Unit *end = batch->units + 8;

        while (it != end) {
            it->next->prev = it->prev;
            it->prev->next = it->next;
            it++;
        }
        FreePage(batch->owner);
        batch->next = pool->freeBatches;
        pool->freeBatches = batch;
    }
    memset(unit->data, 0, 0x200);
}
