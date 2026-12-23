/* CollisionController_UpdateEntries__FP4MobyP19ColCtrlr_UpdateDatafPUc -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the update data with the position and radius of every active entry and
 * returns their number. Also tells where the entry that is due for the
 * environment test went.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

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

typedef struct ColCtrlr_UpdateData {
    CollisionEntry *entry;                  /* 0x00 */
    VEC4 pos;                               /* 0x04 */
    float radius;                           /* 0x14 */
    unsigned int count;                     /* 0x18 */
    unsigned int index;                     /* 0x1C */
} ColCtrlr_UpdateData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    ControllerState *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

unsigned int CollisionController_UpdateEntries__FP4MobyP19ColCtrlr_UpdateDatafPUc(Moby *self, ColCtrlr_UpdateData *data, float dt, unsigned char *envIndex)
{
    ControllerState *state = self->state;
    unsigned int count = 0;
    unsigned char i;

    for (i = 0; i < 16; i++) {
        CollisionEntry *entry = &state->entries[i];
        Moby *moby = entry->moby;

        if (i == state->nextEnvEntry) {
            *envIndex = count;
        }
        if (moby != 0) {
            CopyVec4(&data[count].pos, &moby->pos);
            if ((moby->flags & 0xE) == 0) {
                data[count].index = i;
                data[count].entry = entry;
                data[count].count = 0;
                entry->flags &= ~1;
                data[count].radius = state->entries[i].vtable->getRadius(entry->moby);
                count++;
            }
        }
    }
    return count;
}
