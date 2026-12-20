/* EnemyController_Add__FP4MobyT0P8Navigateff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the slot of an owner in the controller's twelve-slot table, or
 * claims the first free slot for it and marks the owner. Returns 255 when
 * the table is full.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_16CDE8.c.
 */

typedef struct {
    void *owner;        /* 0x00 */
    void *extra;        /* 0x04 */
    char pad_08[8];
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    char pad_18[8];     /* stride 0x20 */
} Entry;

typedef struct {
    char pad_00[0x58];
    Entry *table;       /* 0x58 */
} Ctrl;

typedef struct {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} Moby;

unsigned int EnemyController_Add__FP4MobyT0P8Navigateff(Ctrl *self, Moby *owner, void *extra, float f10, float f14)
{
    Entry *t = self->table;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (owner == t[i].owner) {
            return i;
        }
    }
    for (i = 0; i < 12; i++) {
        if (t[i].owner == 0) {
            t[i].f14 = f14;
            t[i].extra = extra;
            t[i].f10 = f10;
            t[i].owner = owner;
            owner->flags |= 0x10;
            return i;
        }
    }
    return 255;
}
