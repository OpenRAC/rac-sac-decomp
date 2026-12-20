/* DamHydro_Term__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a dam hydro moby: removes its entry from the dynamic grid slot
 * recorded in its record and clears the id, then stops the electric effect
 * attached to the record and clears the pointer.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_159E78.c.
 */

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct DamHydroRec {
    void *electric;          /* 0x00 */
    char pad04[0x18];        /* 0x04 */
    unsigned short id;       /* 0x1C */
    char pad1E;              /* 0x1E */
    unsigned char slot;      /* 0x1F */
} DamHydroRec;

typedef struct DamHydroMoby {
    char pad00[0x58];        /* 0x00 */
    DamHydroRec *rec;        /* 0x58 */
} DamHydroMoby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *o, unsigned int index);
extern void Electric_Stop__FP13Electric_Data(void *electric);

static __inline__ void Release(WorldGrid *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void DamHydro_Term__FP4Moby(DamHydroMoby *self)
{
    DamHydroRec *rec;

    rec = self->rec;
    Release(&G_dynaGrid[rec->slot], &rec->id);
    if (rec->electric != 0) {
        Electric_Stop__FP13Electric_Data(rec->electric);
        rec->electric = 0;
    }
}
