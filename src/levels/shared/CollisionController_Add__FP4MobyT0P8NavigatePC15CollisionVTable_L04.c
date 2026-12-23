/* CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers an object with the collision controller. Returns the index of its
 * entry, or 0xFF when all are taken.
 */

struct Navigate;
struct Moby;

typedef struct CollisionVTable {
    float (*getRadius)(struct Moby *moby);  /* 0x00 */
    int (*isChasing)(struct Moby *moby);    /* 0x04 */
} CollisionVTable;

typedef struct CollisionEntry {
    struct Moby *moby;                      /* 0x00 */
    struct Navigate *navigate;              /* 0x04 */
    float moveX;                            /* 0x08 */
    float moveZ;                            /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    const CollisionVTable *vtable;          /* 0x14 */
} CollisionEntry;

typedef struct ControllerState {
    CollisionEntry entries[16];             /* 0x000 */
    unsigned char nextEnvEntry;             /* 0x180 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state;                 /* 0x58 */
} Moby;

unsigned char CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(Moby *self, Moby *moby, struct Navigate *navigate, const CollisionVTable *vtable)
{
    CollisionEntry *entry = self->state->entries;
    unsigned int i;

    for (i = 0; i < 16; i++, entry++) {
        if (entry->moby == 0) {
            entry->moby = moby;
            entry->navigate = navigate;
            entry->vtable = vtable;
            entry->flags = 0;
            entry->moveX = 0.0f;
            entry->moveZ = 0.0f;
            return i;
        }
    }
    return 0xFF;
}
