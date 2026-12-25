/* HandleDamage__17ReallyBasicGetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage of an accepted type and strength when the moby survives it,
 * and starts the hit reaction again once the last one is old enough. Returns
 * 2 when the hit was taken and -1 when it is left to others.
 */

typedef struct VEC4 VEC4;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} CollisionInfo;

typedef struct {
    char pad_00[0x10];
    CollisionInfo *collision;   /* 0x10 */
} MobyType;

typedef struct {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    float *health;              /* 0x58 */
} Moby;

typedef struct State State;

typedef struct StateMachine {
    int unk_00;
    State *active;              /* 0x04 */
    int unk_08[2];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    unsigned int anim;          /* 0x00 */
    unsigned int minFrames;     /* 0x04 */
    unsigned int typeMask;      /* 0x08 */
    unsigned int strengthMask;  /* 0x0C */
} GetHitConfig;

struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    const GetHitConfig *config; /* 0x0C */
    unsigned int startFrame;    /* 0x10 */
};

extern unsigned int g_frameCount;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ float *GetHealth(Moby *moby)
{
    float *health = 0;

    if (moby->type->collision->flags & 0x4000) {
        health = moby->health;
    }
    return health;
}

int HandleDamage__17ReallyBasicGetHitf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    float *health = GetHealth(self->machine->moby);
    float left;

    if (((1 << type) & self->config->typeMask) && ((1 << strength) & self->config->strengthMask)) {
        left = *health - damage;
        if (left > 0.0f) {
            *health = left;
            if (self->machine->active != self && g_frameCount - self->startFrame > self->config->minFrames && strength != 0) {
                SetActiveState__12StateMachineP5State(self->machine, self);
            }
            return 2;
        }
    }
    return -1;
}
