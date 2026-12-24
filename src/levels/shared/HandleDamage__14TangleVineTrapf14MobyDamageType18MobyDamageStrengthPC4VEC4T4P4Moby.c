/* HandleDamage__14TangleVineTrapf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles damage to an enemy while this trapped state is its active one: type 7
 * ends the hold, other damage takes health, and the hit that uses it up tells
 * the trap moby. After that, type 13 finishes the enemy. When the state is not
 * active, damage of type 16 makes it so, with the source as the trap moby.
 */

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                 /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    float *state;                   /* 0x58: starts with the health */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

struct TangleVineTrap;

typedef struct TrapState {
    int mode;                       /* 0x00 */
    Moby *moby;                     /* 0x04 */
} TrapState;

typedef struct TrapLink {
    int unk_00;
    struct TangleVineTrap *trap;    /* 0x04 */
    int unk_08;
    TrapState *state;               /* 0x0C */
    Moby *target;                   /* 0x10 */
} TrapLink;

typedef struct TrapVTable {
    char pad_00[0x78];
    short delta;                    /* 0x78 */
    short index;
    int (*release)(void *self);     /* 0x7C */
} TrapVTable;

typedef struct TangleVineTrap {
    int unk_00;
    TrapLink *link;                 /* 0x04 */
    TrapVTable *vtable;             /* 0x08 */
} TangleVineTrap;

extern void TangleVineTrap_TargetDied__FP4Moby(Moby *moby);
extern void SetTrap__14TangleVineTrapP4Moby(TangleVineTrap *self, Moby *moby);

static __inline__ int IsInMode(const TrapState *state, int mode)
{
    return state->mode == mode;
}

static __inline__ float *GetHealth(Moby *moby)
{
    float *health = 0;

    if (moby->type->info->flags & 0x4000) {
        health = moby->state;
    }
    return health;
}

int HandleDamage__14TangleVineTrapf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    TangleVineTrap *self, float damage, int type, int strength, const void *position,
    const void *direction, Moby *source)
{
    TrapLink *link = self->link;

    if (link->trap == self) {
        TrapState *state = link->state;
        Moby *target = link->target;
        float *health;

        if (state->mode == 2 && type == 13) {
            target->flags |= 8;
            self->vtable->release((char *)self + self->vtable->delta);
            return 1;
        }
        if (type == 7) {
            state->mode = 3;
            return 1;
        }
        health = GetHealth(target);
        *health -= damage;
        if (*health <= 0.0f && !IsInMode(state, 2)) {
            state->mode = 2;
            TangleVineTrap_TargetDied__FP4Moby(state->moby);
            target->drawFlags = 0xFFFF;
            return 3;
        }
        return 2;
    }
    if (type == 16) {
        SetTrap__14TangleVineTrapP4Moby(self, source);
        return 1;
    }
    return -1;
}
