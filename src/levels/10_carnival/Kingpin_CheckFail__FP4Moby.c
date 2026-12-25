/* Kingpin_CheckFail__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fails the mission when the player has fallen too far behind the kingpin, and
 * warns him once two thirds of that distance are reached. The result of the help call
 * is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    KingpinVars *vars;              /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern int Jack_IsGuardSegmentComplete__Fv(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

/* The player may fall farther behind once the guards are dealt with. */
static __inline__ float GetFailDistance(void)
{
    return Jack_IsGuardSegmentComplete__Fv() ? 80.0f : 30.0f;
}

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

int Kingpin_CheckFail__FP4Moby(Moby *self)
{
    KingpinVars *vars = self->vars;
    float distance = DistanceXZ(&g_pActivePlayer->pos, &self->pos);
    float limit = GetFailDistance();

    if (distance > limit) {
        CaptureClank(vars, 3);
        return 1;
    }
    if (distance > limit * 0.6666f && !HUDHELP_IsHelpShowing__Fv())
        HUDHELP_showHelp__FPCciUibT3("ht_rio_getting_away", -30, 0xFFFFFFFF, 0, 0);
    return 0;
}
