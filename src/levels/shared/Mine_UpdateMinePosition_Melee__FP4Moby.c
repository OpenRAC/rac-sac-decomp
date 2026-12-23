/* Mine_UpdateMinePosition_Melee__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a melee mine beside its base: moves it halfway towards the target point,
 * drift included, and turns it upright.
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

typedef struct MineState {
    MATRIX4 *base; /* 0x00 */
    char pad_04[0x10];
    VEC3 position; /* 0x14 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;         /* 0x30 */
    char pad_3C[0x1C];
    MineState *state; /* 0x58 */
} Moby;

extern const VEC3 D_L03_002D7688;
extern const VEC3 G_UpVector;
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void Mine_GetOscillation__FP4MobyP4VEC3(Moby *moby, VEC3 *out);
extern void Mine_Rotate__FP4MobyPC4VEC3(Moby *moby, const VEC3 *up);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Mine_UpdateMinePosition_Melee__FP4Moby(Moby *moby)
{
    MineState *state = moby->state;
    VEC3 offset;
    VEC3 target;
    VEC3 oscillation;
    VEC3 step;
    VEC3 position;

    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&offset, state->base, &D_L03_002D7688);
    Add(&target, &state->base->pos, &offset);
    Mine_GetOscillation__FP4MobyP4VEC3(moby, &oscillation);
    Add(&target, &target, &oscillation);
    Subtract(&step, &target, &state->position);
    Scale(&step, &step, 0.5f);
    Add(&position, &state->position, &step);
    Copy(&moby->pos, &position);
    Copy(&state->position, &position);
    Mine_Rotate__FP4MobyPC4VEC3(moby, &G_UpVector);
}
