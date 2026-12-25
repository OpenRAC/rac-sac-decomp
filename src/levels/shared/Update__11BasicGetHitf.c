/* Update__11BasicGetHitf -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the knockback, or waits for the hit animation when there is none, and
 * enters the next state when that is over and the state agrees to finish.
 * The time step is not used.
 * The finishing steps are written out in both cases, as the retail code holds them twice.
 */

struct Moby;

struct Navigate;
struct State;

typedef struct LaunchAnims {
    unsigned char anim[4];
} LaunchAnims;

typedef struct BasicGetHitData {
    char knockback[0x20];      /* 0x00 */
    struct Navigate *nav;      /* 0x20 */
    float unk_24;              /* 0x24 */
    LaunchAnims anims;         /* 0x28 */
    unsigned char inKnockback; /* 0x2C */
    unsigned char launchPhase; /* 0x2D */
} BasicGetHitData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicGetHitData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicGetHitConfig {
    unsigned int anim;       /* 0x00 */
    float minInterval;       /* 0x04 */
    int knockback[1];        /* 0x08 */
} BasicGetHitConfig;

typedef struct VTableEntry {
    short delta;
    short index;
    int (*func)(void *self);
} VTableEntry;

typedef struct BasicGetHitVTable {
    char pad_00[0x78];
    VTableEntry finished;    /* 0x78 */
} BasicGetHitVTable;

typedef struct BasicGetHit {
    int unk_00;
    StateMachine *machine;            /* 0x04 */
    const BasicGetHitVTable *vtable;               /* 0x08 */
    const BasicGetHitConfig *config;  /* 0x0C */
    struct State *next;               /* 0x10 */
    unsigned int lastHitFrame;        /* 0x14 */
} BasicGetHit;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int checkLoop);
extern int Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(void *knockback, const void *config, struct Moby *moby, void *mover, unsigned char *phase, LaunchAnims anims);

static __inline__ int UpdateLaunch(BasicGetHitData *data, const BasicGetHitConfig *config, struct Moby *moby, unsigned char *phase, LaunchAnims anims)
{
    return Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(data->knockback, config->knockback, moby, &data->nav, phase, anims);
}

void Update__11BasicGetHitf(BasicGetHit *self, float dt)
{
    BasicGetHitData *data = self->machine->data;

    if (data->inKnockback) {
        if (UpdateLaunch(data, self->config, self->machine->moby, data->launchPhase != 0xFF ? &data->launchPhase : 0, data->anims)) {
            if (self->vtable->finished.func((char *)self + self->vtable->finished.delta))
                SetActiveState__12StateMachineP5State(self->machine, self->next);
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        if (self->vtable->finished.func((char *)self + self->vtable->finished.delta))
            SetActiveState__12StateMachineP5State(self->machine, self->next);
    }
}
