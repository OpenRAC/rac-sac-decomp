/* ArenaAmoeboid_Update__FP4Mobyf -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the amoeboid's state machine, with the matrix at half scale for size 2, and
 * flags the moby when one of two states is active.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 at;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct State {
    char pad_00[0x2C];
} State;

typedef struct ArenaStateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x134];
} ArenaStateMachine;

typedef struct AmoeboidState {
    char pad_00[0xA0];
    int size;                       /* 0xA0 */
    ArenaStateMachine machine;      /* 0xA4 */
    State state_1E0;                /* 0x1E0 */
    char pad_20C[0x58];
    State state_264;                /* 0x264 */
} AmoeboidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    AmoeboidState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void Update__17ArenaStateMachinef(ArenaStateMachine *self, float dt);

static __inline__ int IsInState(const ArenaStateMachine *machine, const State *state)
{
    return machine->current == state;
}

void ArenaAmoeboid_Update__FP4Mobyf(Moby *self, float dt)
{
    AmoeboidState *state = self->state;
    int isSize2 = state->size == 2;

    if (isSize2) {
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 0.5f, 0.5f, 0.5f);
    }
    Update__17ArenaStateMachinef(&state->machine, dt);
    if (IsInState(&state->machine, &state->state_1E0) || IsInState(&state->machine, &state->state_264)) {
        self->flags |= 0x10;
    }
    if (isSize2) {
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 2.0f, 2.0f, 2.0f);
    }
}
