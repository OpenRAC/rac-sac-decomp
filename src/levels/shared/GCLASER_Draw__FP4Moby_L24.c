/* GCLASER_Draw__FP4Moby -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the muzzle points of the laser on the ship, follows the ship's matrix and
 * draws the effect of the current phase: charging, firing or cooling.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct LaserState {
    char pad_00[0x30];
    struct Moby *ship;              /* 0x30 */
} LaserState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    LaserState *state;              /* 0x58 */
} Moby;

typedef struct LaserPoints {
    VEC3 left;                      /* 0x00 */
    VEC3 right;                     /* 0x0C */
    VEC3 muzzle;                    /* 0x18 */
    VEC3 muzzleWorld;               /* 0x24 */
} LaserPoints;

extern LaserPoints D_L24_002213D0;
extern void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *pos, unsigned int bone);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void GCLASER_DoChargeEffect__FP4Moby(Moby *self);
extern void GCLASER_DoFireEffect__FP4Moby(Moby *self);
extern void GCLASER_DoCoolEffect__FP4Moby(Moby *self);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

void GCLASER_Draw__FP4Moby(Moby *self)
{
    LaserState *state = self->state;

    MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(state->ship, &D_L24_002213D0.left, 0x49);
    MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(state->ship, &D_L24_002213D0.right, 0x64);
    MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(state->ship, &D_L24_002213D0.muzzle, 0xB);
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(state->ship, &D_L24_002213D0.muzzleWorld, 0xB, 1, 0);
    AddScaled(&D_L24_002213D0.muzzleWorld, &state->ship->matrix.row[2], 10.0f);
    D_L24_002213D0.muzzle.z += 10.0f;
    CopyMatrix(&self->matrix, &state->ship->matrix);
    switch (self->mode) {
    case 1:
        GCLASER_DoChargeEffect__FP4Moby(self);
        break;
    case 2:
        GCLASER_DoFireEffect__FP4Moby(self);
        break;
    case 3:
        GCLASER_DoCoolEffect__FP4Moby(self);
        break;
    }
}
