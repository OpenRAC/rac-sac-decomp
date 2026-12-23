/* BoltThief_DrawAntenna__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow at the tip of a bolt thief's antenna, or of both antennas for
 * the other forms, in the colour of its current alert level.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int hash;                      /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct ThiefState {
    char pad_00[0x54];
    int alertLevel;                         /* 0x54 */
} ThiefState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    ThiefState *state;                      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
} Moby;

extern unsigned int D_L16_002B7780[];
extern const VEC3 D_L16_002B7750;
extern const VEC3 D_L16_002B7760;
extern const VEC3 D_L16_002B7770;
extern unsigned int g_boltThief_antennaGlow;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

void BoltThief_DrawAntenna__FP4Moby(Moby *moby)
{
    if (!(moby->flags & 0x20)) {
        unsigned int color = D_L16_002B7780[moby->state->alertLevel];
        MATRIX4 bone;
        VEC3 pos;
        VEC3 left;
        VEC3 right;

        if (moby->type->forms[moby->form].hash == 0x0CAD4AF1) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 7, 1, 0);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &bone, &D_L16_002B7750);
            DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, g_boltThief_antennaGlow, 0.2f, 0.2f, color, 0, 0.0f);
        } else {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 7, 1, 0);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&left, &bone, &D_L16_002B7760);
            DRAW_Draw2DCard__FPC4VEC3UiffUiif(&left, g_boltThief_antennaGlow, 0.2f, 0.2f, color, 0, 0.0f);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&right, &bone, &D_L16_002B7770);
            DRAW_Draw2DCard__FPC4VEC3UiffUiif(&right, g_boltThief_antennaGlow, 0.2f, 0.2f, color, 0, 0.0f);
        }
        moby->color = color;
    }
}
