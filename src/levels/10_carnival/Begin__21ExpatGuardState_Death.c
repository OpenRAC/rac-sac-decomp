/* Begin__21ExpatGuardState_Death -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the guard's death: remembers its height, gives back its slot in the
 * crowd and snaps to the death animation.
 */

/* One place in the navigation crowd. */
typedef struct CrowdSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} CrowdSlot;

typedef struct Crowd {
    CrowdSlot slots[12];            /* 0x000 */
    char pad_180[0x14];
    unsigned char usedCount;        /* 0x194 */
} Crowd;

typedef struct NavMesh {
    char pad_00[0x58];
    Crowd *crowd;                   /* 0x58 */
} NavMesh;

typedef struct Navigate {
    char pad_00[0x40];
    NavMesh *mesh;                  /* 0x40 */
} Navigate;

typedef struct GuardData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
    char pad_24[0x7E];
    unsigned char crowdSlot;        /* 0xA2 */
} GuardData;

typedef struct Sub {
    char pad_00[0xB4];
    int field_B4;                   /* 0xB4 */
} Sub;

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x10];
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
    GuardData *data;                /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct DeathData {
    float startHeight;              /* 0x00 */
} DeathData;

typedef struct StateMachine {
    char pad_00[0xC];
    DeathData *stateData;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_Death {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_Death;

extern void *memset(void *dst, int value, unsigned int size);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

static __inline__ CrowdSlot *SlotAt(Crowd *crowd, int index)
{
    return &crowd->slots[index];
}

static __inline__ void FreeSlot(Crowd *crowd, int index)
{
    CrowdSlot *slot = SlotAt(crowd, index);

    if (slot->flags & 1) {
        crowd->usedCount--;
    }
    memset(slot, 0, sizeof(CrowdSlot));
}

static __inline__ void ReleaseSlot(NavMesh *mesh, unsigned char index)
{
    if (index != 0xFF) {
        FreeSlot(mesh->crowd, index);
    }
}

void Begin__21ExpatGuardState_Death(ExpatGuardState_Death *self)
{
    DeathData *state = self->machine->stateData;
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;
    Navigate *navigate = moby->navigate;

    state->startHeight = moby->height;
    if (data->crowdSlot != 0xFF) {
        ReleaseSlot(navigate->mesh, data->crowdSlot);
        moby->flags &= ~0x10;
    }
    data->anim = 0x16;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 0x16, 0.0f);
    moby->sub->field_B4 = 0;
}
