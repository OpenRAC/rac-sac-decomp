/* Level08Turret_DrawSplotch__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the scorch mark of a destroyed turret slightly above its position.
 *
 * The retail code also fills an upward vector that is never read.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

extern int D_L22_003378B4;
extern const VEC3 G_UpVector;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
struct DrawObj;
extern struct DrawObj *DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *pos, const VEC3 *normal, unsigned int material,
                                                    float width, float height, unsigned int color);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void Level08Turret_DrawSplotch__FP4Moby(Moby *self)
{
    VEC3 pos;
    VEC3 up;
    unsigned int material;

    Copy(&pos, &self->pos);
    Set(&up, 0.0f, 1.0f, 0.0f);
    pos.y += 0.2f;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        10, D_L22_003378B4, 0, 0, 1, 0, 0, 1, 6, 0);
    DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(&pos, &G_UpVector, material, 1.0f, 1.0f, 0xFF006699);
}
