/* OperaSandbag_Update__FP4Mobyf -- 196 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the sandbag fall while it turns about its own axis, and makes it burst
 * when it reaches the floor. Until then the material of the debris is
 * refreshed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

typedef struct SandbagState {
    VEC3 axis;                      /* 0x00 */
    float turnSpeed;                /* 0x0C */
} SandbagState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    SandbagState *state;            /* 0x58 */
} Moby;

extern int g_ParticleTextureHandles[];
extern GENPAR_UVColorRotVelGravConfig D_L18_00214478;

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *m, const MATRIX3 *rotation);
extern void OperaSandbag_Explode__FP4Moby(Moby *self);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);

void OperaSandbag_Update__FP4Mobyf(Moby *self, float dt)
{
    SandbagState *state = self->state;
    MATRIX3 rotation;

    self->matrix.pos.y -= 13.0f * (1.0f / 25.0f);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &state->axis, state->turnSpeed);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    if (self->matrix.pos.y <= 0.0f) {
        OperaSandbag_Explode__FP4Moby(self);
    } else {
        unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 3, 10, 0);

        GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L18_00214478, material);
    }
}
