/* Lvl07Generator_Term__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the generator's grid entry, marks its slot empty and frees the
 * five pooled effect pointers held by the slot, clearing each one that is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/OmniKeyLock_Term__FP4Moby.c
 * (release pattern).
 */

struct Electric_Data;

typedef struct {
    char pad68[0x68];
} GenGrid;

typedef struct {
    unsigned short handle;          /* 0x00 */
    char pad_02;                    /* 0x02 */
    unsigned char pool;             /* 0x03 */
    char pad_04[4];                 /* 0x04 */
    struct Electric_Data *fx[5];    /* 0x08 .. 0x18 */
} GenSlot;

typedef struct {
    char pad_00[0x58];
    GenSlot *slot;                  /* 0x58 */
} GenOwner;

extern GenGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(GenGrid *grid, unsigned int index);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);

static __inline__ void Release(GenGrid *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void Lvl07Generator_Term__FP4Moby(GenOwner *o)
{
    GenSlot *slot = o->slot;
    struct Electric_Data **p;
    unsigned int i;

    Release(&G_dynaGrid[slot->pool], &slot->handle);

    i = 0;
    p = &slot->fx[0];
    do {
        struct Electric_Data *v = *p;
        i++;
        if (v != 0) {
            Electric_FreePooledData__FP13Electric_Data(v);
            *p = 0;
        }
        p++;
    } while (i < 5);
}
