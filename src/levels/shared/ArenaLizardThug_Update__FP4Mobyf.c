/* ArenaLizardThug_Update__FP4Mobyf -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the thug's state machine. A large thug is brought to unit scale for the
 * update and scaled up again afterwards. The active homing beacon is forgotten when
 * one of two of its flags is set.
 */

struct MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct ArenaStateMachine {
    char pad_00[0x38C];
} ArenaStateMachine;

typedef struct LizardThugState {
    char pad_00[0xA4];
    struct Moby *homingBeacon;      /* 0x0A4 */
    ArenaStateMachine machine;      /* 0x0A8 */
} LizardThugState;

typedef struct Moby {
    char matrix[0x40];              /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    LizardThugState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, struct MATRIX4 *m, float x, float y,
                                                              float z);
extern void Update__17ArenaStateMachinef(ArenaStateMachine *self, float dt);

/* The large thug has a form of its own. */
static __inline__ int IsLargeThug(const Moby *moby)
{
    return moby->type->forms[moby->form].id == 0x0E49420F;
}

void ArenaLizardThug_Update__FP4Mobyf(Moby *self, float dt)
{
    LizardThugState *state = self->state;
    int large = IsLargeThug(self);

    if (large) {
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (struct MATRIX4 *)self->matrix, 1.0f / 1.75f,
                                                          1.0f / 1.75f, 1.0f / 1.75f);
    }
    if (state->homingBeacon != 0 && (state->homingBeacon->flags & 6)) {
        state->homingBeacon = 0;
    }
    Update__17ArenaStateMachinef(&state->machine, dt);
    if (large) {
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (struct MATRIX4 *)self->matrix, 1.75f, 1.75f, 1.75f);
    }
}
