/* Begin__28ExpatGuardState_CatchKingpin -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the guard to its place beside the Kingpin, walking for the first 90 frames.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct GuardData {
    char pad_00[0x24];
    Moby *kingpin;                  /* 0x24 */
    char pad_28[0x28];
    float offsetX;                  /* 0x50 */
    float offsetZ;                  /* 0x54 */
} GuardData;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    GuardData *data;                /* 0x58 */
};

typedef struct CatchKingpinData {
    int runTimer;                   /* 0x00 */
    unsigned char running;          /* 0x04 */
} CatchKingpinData;

typedef struct StateMachine {
    char pad_00[0xC];
    CatchKingpinData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_CatchKingpin {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_CatchKingpin;

extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *pos);
extern void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby);

static __inline__ void Set(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void Begin__28ExpatGuardState_CatchKingpin(ExpatGuardState_CatchKingpin *self)
{
    Moby *moby = self->machine->moby;
    CatchKingpinData *state = self->machine->data;
    GuardData *data = moby->data;
    VEC4 place;

    Set(&place, data->offsetX, 0.0f, data->offsetZ, 1.0f);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&place, &data->kingpin->matrix, &place);
    ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &place);
    state->runTimer = 90;
    state->running = 0;
    ExpatGuard_BlendToWalk__FP4Moby(moby);
}
