/* VehicleObstacleMineShared_ExplosionUpdate__FP4MobyPC4VEC3 -- 588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the growing, fading blast sphere of a mine, applies its damage and
 * advances the explosion timer.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct UV {
    float u;
    float v;
} UV;

typedef struct MATRIX43 {
    VEC3 right;
    VEC3 up;
    VEC3 at;
    VEC3 pos;
} MATRIX43;

typedef struct Moby {
    char pad_00[0x70];
    float timer; /* 0x70 */
} Moby;

typedef struct DRAW_VertexUVColorPos DRAW_VertexUVColorPos;

extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern int D_L17_002A7988;
extern DRAW_VertexUVColorPos *D_L17_001FAC00;
extern const UV D_L17_00231218;

extern int rand(void);
extern int DRAW_GetSphereVertexCount__Fii(int rings, int segments);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const DRAW_VertexUVColorPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cullMode);
extern void func_L17_0E94F8(Moby *self, const VEC3 *pos, float radius);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void VehicleObstacleMineShared_ExplosionUpdate__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos)
{
    if (!(self->timer > 1.0f)) {
        int count = DRAW_GetSphereVertexCount__Fii(8, 16);
        unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L17_002A7988, 0, 0, 1, 0, 0, 3, 5, 0);
        unsigned int color = ((int)((1.0f - self->timer) * 255.0f) << 24) | 0xFFFFFF;
        float height = self->timer * 1.5f + 0.5f;
        float radius = self->timer * 2.5f + 0.5f;
        MATRIX43 matrix;

        CopyVec3(&matrix.pos, pos);
        ScaleVec3(&matrix.at, &G_UpVector, height);
        ScaleVec3(&matrix.up, &G_LeftVector, radius);
        ScaleVec3(&matrix.right, &G_AtVector, radius);
        {
            UV scroll = { RandomUnit() };

            DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(D_L17_001FAC00, count, &matrix, &scroll, &D_L17_00231218, color, material, 2);
        }
        func_L17_0E94F8(self, pos, radius);
        self->timer += 1.0f / 12.0f;
    }
}
