/* Begin__17GemGuard_Surprise -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the surprise animation, remembers the direction the guard faces, takes
 * the controls from the player and turns the camera to the guard.
 * Whether the camera accepted the guard is not looked at.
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

typedef struct GemGuardState {
    char pad_00[0x34];
    VEC4 direction;             /* 0x34 */
} GemGuardState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    GemGuardState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GemGuard_Surprise {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} GemGuard_Surprise;

extern void Begin__13BasicPlayAnim(GemGuard_Surprise *self);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int Level05CasinoController_SetCamFocusMoby__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

void Begin__17GemGuard_Surprise(GemGuard_Surprise *self)
{
    Moby *moby;

    Begin__13BasicPlayAnim(self);
    moby = self->machine->moby;
    Copy(&moby->state->direction, &moby->matrix.forward);
    CONTROLLER_SetActiveContext__FUi(0x1000);
    Level05CasinoController_SetCamFocusMoby__FP4Moby(moby);
}
