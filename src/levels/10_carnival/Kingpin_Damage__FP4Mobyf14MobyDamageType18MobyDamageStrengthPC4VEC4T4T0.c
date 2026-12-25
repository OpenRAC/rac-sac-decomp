/* Kingpin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The kingpin takes no damage, but an attack by one of four kinds of objects makes
 * him catch Clank when the mission may fail.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct CapturedClankState {
    char pad_00[0xC];
    unsigned char captureType;      /* 0x0C */
} CapturedClankState;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct KingpinVars {
    char pad_00[0xE8];
    StateMachine machine;           /* 0xE8 */
    char pad_F0[0x50];
    CapturedClankState capturedClank;   /* 0x140 */
} KingpinVars;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    KingpinVars *vars;              /* 0x58 */
} Moby;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int Kingpin_ShouldFail__FP4Moby(Moby *self);

static __inline__ void SetCaptureType(CapturedClankState *state, int type)
{
    state->captureType = type;
}

static __inline__ void CaptureClank(KingpinVars *vars, int type)
{
    CapturedClankState *state = &vars->capturedClank;

    SetCaptureType(state, type);
    SetActiveState__12StateMachineP5State(&vars->machine, (State *)state);
}

int Kingpin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float amount, int type,
                                                                            int strength, const VEC4 *pos,
                                                                            const VEC4 *dir, Moby *attacker)
{
    if (attacker != 0) {
        unsigned char category = attacker->type->category;

        if (category == 3 || category == 11 || category == 13 || category == 14) {
            KingpinVars *vars = self->vars;

            if (Kingpin_ShouldFail__FP4Moby(self))
                CaptureClank(vars, 1);
        }
    }
    return 0;
}
