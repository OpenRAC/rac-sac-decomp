/* Spawn__16MidgeSpawnerPoofP4MobyT1 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the first moby in the effect and hands the second one to the
 * effect's virtual spawn handler.
 */

struct Moby;

typedef struct MidgeSpawnerPoofVTable {
    char pad_00[0x18];
    short delta_18;                 /* 0x18, this adjustment */
    char pad_1A[2];
    int (*func_1C)(void *self, struct Moby *moby);  /* 0x1C */
} MidgeSpawnerPoofVTable;

typedef struct MidgeSpawnerPoof {
    char pad_00[8];
    MidgeSpawnerPoofVTable *vt;       /* 0x08 */
    struct Moby *moby;              /* 0x0C */
} MidgeSpawnerPoof;

void Spawn__16MidgeSpawnerPoofP4MobyT1(MidgeSpawnerPoof *self, struct Moby *moby, struct Moby *target)
{
    self->moby = moby;
    self->vt->func_1C((char *)self + self->vt->delta_18, target);
}
