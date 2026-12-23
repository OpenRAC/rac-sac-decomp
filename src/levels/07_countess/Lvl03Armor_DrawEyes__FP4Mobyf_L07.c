/* Lvl03Armor_DrawEyes__FP4Mobyf -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the two glowing eyes of the suit of armor as cards in front of its
 * helmet; they grow and turn red as the given amount goes from 0 to 1.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern const VEC3 G_UpVector;
extern int D_L07_0031210C;
extern const VEC3 D_L07_00299C80[2];

extern float sqrtf(float x);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, int arg5, float angle, int arg7);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out->x = v->x * inv;
    out->y = v->y * inv;
    out->z = v->z * inv;
}

void Lvl03Armor_DrawEyes__FP4Mobyf(Moby *self, float amount)
{
    VEC3 side;
    unsigned int material;
    unsigned int color;
    float size;
    unsigned int i;

    Cross(&side, (const VEC3 *)&self->matrix.row[0], &G_UpVector);
    Normalize(&side, &side);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L07_0031210C, 0, 1, 1, 1, 1, 3, 0, 0);
    color = MU_LerpColor__FUiUif(0xFF111111, 0xFF0000FF, amount);
    size = amount * 0.14f + 0.01f;
    for (i = 0; i < 2; i++) {
        const VEC3 *offset = &D_L07_00299C80[i];
        VEC3 pos;

        AddScaled(&pos, (const VEC3 *)&self->matrix.row[3], (const VEC3 *)&self->matrix.row[0], offset->x);
        pos.y = self->matrix.row[3].y + offset->y;
        AddScaled(&pos, &pos, &side, offset->z);
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, material, size, size, color, 0, 0.0f, 0);
    }
}
