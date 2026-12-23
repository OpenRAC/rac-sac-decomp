/* Update__12Piggy_Wanderf -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the piggy towards its wander target. When it arrives or its time
 * runs out, picks the next state, at random unless the piggy is held back.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl;
    int unk_0C;
    int unk_10;
} State;

typedef struct Moby Moby;

typedef struct PiggyVars {
    char pad_00[0x64];
    Moby *marker;          /* 0x64 */
    char pad_68[0x9];
    unsigned char passive; /* 0x71 */
    char pad_72[0xA2];
    State idle;            /* 0x114 */
    State bite;            /* 0x128 */
    State chase;           /* 0x13C */
} PiggyVars;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;         /* 0x30 */
    char pad_3C[0x1C];
    PiggyVars *vars;  /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0xC];
    VEC3 *target; /* 0x0C */
    Moby *moby;   /* 0x10 */
} StateMachine;

typedef struct Piggy_Wander {
    int unk_00;
    StateMachine *machine; /* 0x04 */
    char pad_08[8];
    float timeLeft;        /* 0x10 */
} Piggy_Wander;

extern int rand(void);
extern int GoToPoint__12Piggy_WanderP4MobyPC4VEC317PiggyNormalSpeeds(Piggy_Wander *self, Moby *moby,
                                                                     const VEC3 *point, int speed);
extern void PiggyNormal_Moved__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Update__12Piggy_Wanderf(Piggy_Wander *self, float dt)
{
    Moby *moby = self->machine->moby;
    PiggyVars *vars = moby->vars;
    int arrived;
    float chance;

    arrived = GoToPoint__12Piggy_WanderP4MobyPC4VEC317PiggyNormalSpeeds(self, moby, self->machine->target, 1);
    PiggyNormal_Moved__FP4Moby(moby);
    if (vars->marker != 0) {
        CopyVec(&vars->marker->pos, &moby->pos);
    }
    if (self->timeLeft <= 0.0f || arrived) {
        chance = rand() * (1.0f / 2147483648.0f);
        if (!vars->passive) {
            if (chance <= 0.2f) {
                SetActiveState__12StateMachineP5State(self->machine, &vars->chase);
                return;
            }
            if (chance <= 0.4f) {
                SetActiveState__12StateMachineP5State(self->machine, &vars->bite);
                return;
            }
        }
        SetActiveState__12StateMachineP5State(self->machine, &vars->idle);
    }
}
