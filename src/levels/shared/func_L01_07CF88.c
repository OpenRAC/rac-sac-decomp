/* func_L01_07CF88 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a unit to the free list of its pool. When the last unit of its
 * batch comes back, the units of the batch leave the list and the batch is
 * released. The data of the unit is then cleared.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_098380.c.
 */

typedef struct PAR_Unit PAR_Unit;
typedef struct PAR_Batch PAR_Batch;

struct PAR_Unit {
    PAR_Unit *next; /* 0x0 */
    PAR_Unit *prev; /* 0x4 */
    void *data;     /* 0x8 */
    char pad_0C[4];
};

struct PAR_Batch {
    PAR_Batch *owner;       /* 0x00 */
    PAR_Unit units[2];      /* 0x04 */
    PAR_Batch *next;        /* 0x24 */
    unsigned int used;      /* 0x28 */
};

typedef struct {
    PAR_Unit *next;
    PAR_Unit *prev;
} PAR_List;

typedef struct PAR_PooledUnits {
    PAR_Batch *freeBatches; /* 0x0 */
    PAR_List freeUnits;     /* 0x4 */
    PAR_Batch *batches;     /* 0xC */
} PAR_PooledUnits;

extern PAR_PooledUnits D_L01_003223DC;

extern void func_L01_07CDA8(PAR_PooledUnits *pool, PAR_Batch *batch);
extern void *memset(void *dst, int value, unsigned int size);

void func_L01_07CF88(PAR_PooledUnits *pool, PAR_Unit *unit)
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
        PAR_Unit *end = batch->units + 2;

        while (it != end) {
            it->next->prev = it->prev;
            it->prev->next = it->next;
            it++;
        }
        func_L01_07CDA8(&D_L01_003223DC, batch->owner);
        batch->next = pool->freeBatches;
        pool->freeBatches = batch;
    }
    memset(unit->data, 0, 0x100);
}
