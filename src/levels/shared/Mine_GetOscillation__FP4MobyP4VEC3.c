/* Mine_GetOscillation__FP4MobyP4VEC3 -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how far a hovering mine drifted since the last frame and advances
 * the two rotating phases that drive the drift.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct MATRIX4 {
    float rows[3][4]; /* 0x00 */
    VEC3 pos;         /* 0x30 */
    float pos_w;      /* 0x3C */
} MATRIX4;

typedef struct Phase {
    float x;       /* 0x0 */
    float y;       /* 0x4 */
    float cosStep; /* 0x8 */
    float sinStep; /* 0xC */
} Phase;

typedef struct MineState {
    MATRIX4 *base;    /* 0x000 */
    char pad_004[0x1C];
    VEC3 oscillation; /* 0x020 */
    char pad_02C[0xE4];
    Phase sideways;   /* 0x110 */
    Phase vertical;   /* 0x120 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;         /* 0x30 */
    char pad_3C[0x1C];
    MineState *state; /* 0x58 */
} Moby;

extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AdvancePhase(Phase *phase)
{
    float y = phase->cosStep * phase->y + phase->sinStep * phase->x;
    float x = phase->cosStep * phase->x - phase->sinStep * phase->y;

    phase->x = x;
    phase->y = y;
}

void Mine_GetOscillation__FP4MobyP4VEC3(Moby *moby, VEC3 *out)
{
    MineState *state = moby->state;
    VEC3 local = {state->sideways.y * 2.0f, 0.0f, state->vertical.y * 2.0f};
    VEC3 world;

    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&world, state->base, &local);
    Subtract(out, &world, &state->oscillation);
    Copy(&state->oscillation, &world);
    AdvancePhase(&state->sideways);
    AdvancePhase(&state->vertical);
}
