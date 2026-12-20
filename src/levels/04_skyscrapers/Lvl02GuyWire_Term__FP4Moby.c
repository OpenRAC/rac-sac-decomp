/* Lvl02GuyWire_Term__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the pool entry held by the attached slot, marks the slot as
 * empty, and destroys the three particle groups of the slot when the
 * moby's flag byte is set.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CameraStand_Term__FP4Moby.c.
 */

typedef struct {
    char pad68[0x68];
} Obj;

typedef struct {
    unsigned short handle;          /* 0x00 */
    char pad_02;                    /* 0x02 */
    unsigned char pool;             /* 0x03 */
} Slot;

typedef struct {
    char pad_00[0x46];
    unsigned char f46;              /* 0x46 */
    char pad_47[0x58 - 0x47];
    Slot *slot;                     /* 0x58 */
} Owner;

extern Obj G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(Obj *o, unsigned int index);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void Lvl02GuyWire_Term__FP4Moby(Owner *o)
{
    Slot *slot = o->slot;
    char *base = (char *)slot;

    Release(&G_dynaGrid[slot->pool], &slot->handle);
    if (o->f46 != 0) {
        PAR_DestroyGroup__FP9PAR_Group(base + 0x08);
        PAR_DestroyGroup__FP9PAR_Group(base + 0x68);
        PAR_DestroyGroup__FP9PAR_Group(base + 0xC8);
    }
}
