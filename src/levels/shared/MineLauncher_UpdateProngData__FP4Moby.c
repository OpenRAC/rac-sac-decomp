/* MineLauncher_UpdateProngData__FP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the world positions of the three prongs of the mine launcher from
 * their offsets in the space of the weapon.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    char pad_00[0x40];
    VEC3 prongA;                /* 0x40 */
    VEC3 prongB;                /* 0x4C */
    VEC3 prongC;                /* 0x58 */
} MineLauncherState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    MineLauncherState *state;   /* 0x58 */
} Moby;

extern const VEC3 D_L03_002D7790;
extern const VEC3 D_L03_002D77A0;
extern const VEC3 D_L03_002D77B0;

extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void MineLauncher_UpdateProngData__FP4Moby(Moby *self)
{
    MineLauncherState *state = self->state;

    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&state->prongA, (const MATRIX4 *)self, &D_L03_002D7790);
    Add(&state->prongA, &state->prongA, &self->pos);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&state->prongB, (const MATRIX4 *)self, &D_L03_002D77A0);
    Add(&state->prongB, &state->prongB, &self->pos);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&state->prongC, (const MATRIX4 *)self, &D_L03_002D77B0);
    Add(&state->prongC, &state->prongC, &self->pos);
}
