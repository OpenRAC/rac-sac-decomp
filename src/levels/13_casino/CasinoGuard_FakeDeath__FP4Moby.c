/* CasinoGuard_FakeDeath__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a casino guard vanish as if he had died: a burst of pieces, a flash
 * and a sound, then he is hidden, marked at the guard controller, taken out of the
 * world grid and left without a state until his respawn time is over.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

struct State;

/* One guard's record in the controller that commands it. */
typedef struct GuardRecord {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} GuardRecord;

typedef struct GuardController {
    GuardRecord guards[12];         /* 0x000 */
} GuardController;

typedef struct CasinoGuardParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
    char pad_3C[0x10];
    float respawnTime;              /* 0x4C */
} CasinoGuardParams;

typedef struct CasinoGuardState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x008 */
    char pad_20[0x34];
    unsigned char record;           /* 0x054 */
    char pad_55[0x84];
    unsigned char respawning;       /* 0x0D9 */
    char pad_DA[2];
    float respawnTimer;             /* 0x0DC */
    char pad_E0[4];
    StateMachine machine;           /* 0x0E4 */
} CasinoGuardState;

extern SOUND_ASSET_HANDLE D_L13_0039DBE8;

extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float b, unsigned char c, int d);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SetGuardFlags(GuardController *controller, unsigned char index, int mask)
{
    GuardRecord *record = &controller->guards[index];

    record->flags |= mask;
}

static __inline__ void RemoveTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void StartRespawnTimer(CasinoGuardState *state, float time)
{
    state->respawning = 1;
    state->respawnTimer = time;
}

void CasinoGuard_FakeDeath__FP4Moby(Moby *self)
{
    CasinoGuardParams *params = self->params;
    CasinoGuardState *state = self->state;
    VEC3 center;

    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0xE154F91);
    AddScaled(&center, &self->matrix.pos, &self->matrix.up, 0.5f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &center);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L13_0039DBE8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    self->flags |= 0x20;
    SetGuardFlags(params->controller->state, state->record, 4);
    SetGuardFlags(params->controller->state, state->record, 0x10);
    RemoveTransient(&state->link);
    SetActiveState__12StateMachineP5State(&state->machine, 0);
    StartRespawnTimer(state, params->respawnTime);
}
