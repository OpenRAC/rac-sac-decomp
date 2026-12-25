/* HitEnd__15GemGuard_Patrol -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * At the end of a path the guard takes the next of its four paths; after the
 * last one it is put at its final place and changes state.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Curve Curve;

typedef struct GemGuardParams {
    char pad_00[0x38];
    Curve *paths[4];            /* 0x38 */
    MATRIX4 *finalPlace;        /* 0x48 */
} GemGuardParams;

typedef struct State {
    char data[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct GemGuardState {
    unsigned char numPoints;    /* 0x00 */
    unsigned char path;         /* 0x01 */
    char pad_02[0x6E];
    StateMachine machine;       /* 0x70 */
    State next;                 /* 0x84 */
} GemGuardState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    GemGuardParams *params;     /* 0x54 */
    GemGuardState *state;       /* 0x58 */
} Moby;

typedef struct GemGuard_Patrol {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} GemGuard_Patrol;

extern void SetPath__15GemGuard_PatrolP5Curve(GemGuard_Patrol *self, Curve *path);
extern void HitPoint__15GemGuard_Patrol(GemGuard_Patrol *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

void HitEnd__15GemGuard_Patrol(GemGuard_Patrol *self)
{
    Moby *moby = self->machine->moby;
    GemGuardState *state = moby->state;
    GemGuardParams *params = moby->params;

    if (++state->path < 4) {
        SetPath__15GemGuard_PatrolP5Curve(self, params->paths[state->path]);
    } else {
        Copy(&moby->matrix.pos, &params->finalPlace->pos);
        SetActiveState__12StateMachineP5State(&state->machine, &state->next);
    }
    HitPoint__15GemGuard_Patrol(self);
    MOBY_Moved__FP4Moby(moby);
}
