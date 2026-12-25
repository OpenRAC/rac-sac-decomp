/* OperaShared_TerminateMoby__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes an opera enemy out of the dynamic grid and gives its slot back to its
 * controller, which is the enemy controller or a collision controller.
 */

#define ENEMY_CONTROLLER_ID 0x0DF700B4
#define NO_SLOT 0xFF

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct OperaSharedState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[8];
    struct Moby *controller;        /* 0x28 */
    char pad_2C[4];
    unsigned int slot;              /* 0x30 */
} OperaSharedState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

typedef struct EnemyEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemyEntry;

typedef struct EnemyControllerState {
    EnemyEntry entries[12];         /* 0x000 */
    char pad_180[0x14];
    unsigned char activeCount;      /* 0x194 */
} EnemyControllerState;

extern void *memset(void *dst, int value, unsigned int size);
extern void CollisionController_Remove__FP4MobyUi(Moby *controller, unsigned int slot);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void EnemyController_Remove(Moby *controller, unsigned int slot)
{
    EnemyControllerState *state = controller->state;
    EnemyEntry *entry = &state->entries[slot];

    if (entry->flags & 1)
        state->activeCount--;
    memset(entry, 0, sizeof(EnemyEntry));
}

void OperaShared_TerminateMoby__FP4Moby(Moby *self)
{
    OperaSharedState *state = self->state;

    Unlink(&state->link);
    if (state->controller->type->id == ENEMY_CONTROLLER_ID) {
        if (state->slot != NO_SLOT) {
            EnemyController_Remove(state->controller, state->slot);
            state->slot = NO_SLOT;
        }
    } else {
        if (state->slot != NO_SLOT) {
            CollisionController_Remove__FP4MobyUi(state->controller, state->slot);
            state->slot = NO_SLOT;
        }
    }
}
