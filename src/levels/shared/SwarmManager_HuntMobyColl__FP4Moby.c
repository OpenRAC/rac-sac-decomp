/* SwarmManager_HuntMobyColl__FP4Moby -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the live enemies around the swarm and hands them out to the bees
 * whose target is gone; returns the number of enemies found.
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

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags,
    int ignoreFlags, int category);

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

int SwarmManager_HuntMobyColl__FP4Moby(Moby *self)
{
    Moby *found[32];
    SwarmState *state = self->state;
    int count;
    int next;
    int i;
    unsigned int slot;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        found, 32, &self->pos, 15.0f, 0x129, 0x101, 2, 1);
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if ((moby->flags & 0x42F) != 1 || moby == state->unk_00->moby) {
            found[i] = found[--count];
            i--;
        }
    }

    for (slot = 0, next = 0; slot < 7; slot++) {
        if (!state->busy[slot] && IsTargetGone(&state->targets[slot])) {
            if (slot != state->worker) {
                state->targets[slot].kind = 0;
                state->targets[slot].moby = found[next++];
                if (next == count) {
                    next = 0;
                }
            }
        }
    }
    return count;
}
