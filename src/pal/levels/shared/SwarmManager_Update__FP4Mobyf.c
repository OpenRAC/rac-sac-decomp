/* SwarmManager_Update__FP4Mobyf -- 840 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the swarm: waits, looks for enemies nearby, then sends the bees after
 * their targets and keeps the worker bee busy. The swarm expires after a minute
 * unless its mine is a super hive.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;             /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                    /* 0x30 */
    char pad_3C[4];
    MobyType *type;              /* 0x40 */
    unsigned char form;          /* 0x44 */
    unsigned char mode;          /* 0x45 */
    char pad_46[0x58 - 0x46];
    void *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;          /* 0x64 */
    char pad_68[8];
    float timer;                 /* 0x70 */
} Moby;

typedef struct TargetEntity {
    int kind;                    /* 0x00 */
    Moby *moby;                  /* 0x04 */
    char pad_08[0xC];
} TargetEntity;

typedef struct Hive {
    char pad_000[0x260];
    Moby *moby;                  /* 0x260 */
} Hive;

typedef struct SwarmState {
    Hive *unk_00;                /* 0x00 */
    TargetEntity targets[7];     /* 0x04 */
    Moby *bees[7];               /* 0x90 */
    unsigned int attackers;      /* 0xAC */
    Moby *mine;                  /* 0xB0 */
    unsigned char busy[7];       /* 0xB4 */
    float age;                   /* 0xBC */
    int worker;                  /* 0xC0 */
} SwarmState;

extern Moby *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern int BeeMine_IsSuperHive__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SwarmManager_ProxMobyColl__FP4Mobyf(Moby *self, float range);
extern void SwarmManager_ActivateBees__FP4Moby(Moby *self);
extern int SwarmManager_HuntMobyColl__FP4Moby(Moby *self);
extern void SwarmManager_ClearTargets__FP4Moby(Moby *self);
extern int ExplosiveBee_CanAttack__FP4Moby(Moby *bee);
extern void ExplosiveBee_SetTarget__FP4MobyT017BeeMineTargetType(Moby *bee, Moby *target, int type);
extern void SwarmManager_WorkerBee__FP4Moby(Moby *self);
extern void ExplosiveBee_SetTargetEntity__FP4MobyPC25SwarmManager_TargetEntity17BeeMineTargetType(
    Moby *bee, const TargetEntity *target, int type);

static __inline__ int IsMobyGone(Moby *moby)
{
    return (moby->flags & 0x42F) != 1
        || (moby->type->id == 0x23823240 && moby->mode >= 3)
        || (moby->type->id == 0x804865E2 && moby->mode != 3);
}

static __inline__ int IsTargetGone(TargetEntity *target)
{
    switch (target->kind) {
    case 0:
        return IsMobyGone(target->moby);
    case 1:
        return 0;
    default:
        return 1;
    }
}

void SwarmManager_Update__FP4Mobyf(Moby *self, float dt)
{
    SwarmState *state = self->state;
    int found;

    MOBY_GetOwner__FPC4Moby(self);
    if (!BeeMine_IsSuperHive__FP4Moby(state->mine)) {
        state->age += 1.0f / 25.0f;
    }
    if (state->age >= 60.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    found = 0;
    if (self->mode == 1 && (self->timer += 1.0f) > 40.0f) {
        self->mode = 2;
    } else if (self->mode == 2) {
        self->timer = 10.0f;
        state->attackers = 0;
        found = SwarmManager_ProxMobyColl__FP4Mobyf(self, 6.0f);
    }

    if (found || self->mode == 3) {
        unsigned int sent;
        unsigned int i;

        self->mode = 3;
        SwarmManager_ActivateBees__FP4Moby(self);
        if (!SwarmManager_HuntMobyColl__FP4Moby(self)) {
            self->mode = 2;
            SwarmManager_ClearTargets__FP4Moby(self);
            return;
        }
        sent = 0;
        for (i = 0; i < 7; i++) {
            if (sent < state->attackers) {
                Moby *bee = state->bees[i];

                if (bee != 0 && ExplosiveBee_CanAttack__FP4Moby(bee)) {
                    if ((bee->mode == 4 || bee->mode == 2) && state->targets[i].kind == 0) {
                        ExplosiveBee_SetTarget__FP4MobyT017BeeMineTargetType(bee, state->targets[i].moby, 1);
                    }
                    sent++;
                }
            }
        }
    }

    if (state->worker != -1) {
        Moby *bee = state->bees[state->worker];

        if (IsTargetGone(&state->targets[state->worker])) {
            SwarmManager_WorkerBee__FP4Moby(self);
        }
        if (bee->mode == 4 || bee->mode == 2) {
            switch (state->targets[state->worker].kind) {
            case 0:
                ExplosiveBee_SetTarget__FP4MobyT017BeeMineTargetType(
                    bee, state->targets[state->worker].moby, 2);
                break;
            case 1:
                ExplosiveBee_SetTargetEntity__FP4MobyPC25SwarmManager_TargetEntity17BeeMineTargetType(
                    bee, &state->targets[state->worker], 2);
                break;
            }
        }
    }
}
