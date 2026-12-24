/* Update__18JackState_ThrowHatf -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When animation 0x16 is done, plays animation 0x17 at double speed. When that one is done,
 * Jack goes on to the next point of his path.
 */

typedef struct ApeObj {
    char pad_00[0x10];
    float animSpeed;            /* 0x10 */
} ApeObj;

typedef struct State {
    int field_00;
    void *owner;                /* 0x04 */
    const void *vtbl;           /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    void *transient;            /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct JackData {
    char pad_00[0x20];
    unsigned int anim;          /* 0x20 */
    StateMachine machine;       /* 0x24 */
    char pad_38[0x19];
    unsigned char pathIndex;    /* 0x51 */
    char pad_52[0x52];
    State walkPath;             /* 0xA4 */
} JackData;

typedef struct Moby {
    char pad_00[0x48];
    ApeObj *object;             /* 0x48 */
    char pad_4C[8];
    struct JackParams *params;  /* 0x54 */
    JackData *state;            /* 0x58 */
} Moby;

typedef struct JackState_ThrowHat {
    int field_00;
    StateMachine *machine;      /* 0x04 */
} JackState_ThrowHat;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Update__18JackState_ThrowHatf(JackState_ThrowHat *self, float dt)
{
    Moby *moby = self->machine->moby;
    JackData *state = moby->state;

    switch (state->anim) {
    case 0x16:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            state->anim = 0x17;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x17, 0.1f, 0, 1, 0.0f);
            moby->object->animSpeed = 2.0f;
        }
        break;
    case 0x17:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            state->pathIndex++;
            SetActiveState__12StateMachineP5State(&state->machine, &state->walkPath);
        }
        break;
    }
}
