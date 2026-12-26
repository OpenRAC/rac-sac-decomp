/* ImmatureSpore_PostAnimCallback__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the animated spore bone: stores its position and moves the stand-in
 * moby there, or creates it the first time.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct ImmatureSporeState {
    char pad_00[8];
    Moby *fake;                     /* 0x08 */
    VEC3 pos;                       /* 0x0C */
} ImmatureSporeState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ImmatureSporeState *state;      /* 0x58 */
};

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int a, int b);
extern void IMSporeFakeMoby_Moved__FP4Moby(Moby *moby);
extern Moby *IMSporeFakeMoby_Spawn__FP4MobyPC7MATRIX4(Moby *owner, const MATRIX4 *matrix);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ImmatureSpore_PostAnimCallback__FP4Moby(Moby *self)
{
    ImmatureSporeState *state = self->state;
    MATRIX4 matrix;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &matrix, 4, 0, 0);
    CopyVec3(&state->pos, (const VEC3 *)&matrix.row[3]);
    if (state->fake != 0) {
        CopyVec3(&state->fake->pos, &state->pos);
        IMSporeFakeMoby_Moved__FP4Moby(state->fake);
    } else {
        state->fake = IMSporeFakeMoby_Spawn__FP4MobyPC7MATRIX4(self, &matrix);
    }
}
