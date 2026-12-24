/* ArenaMolotovCocktail_DrawSplotch__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flat glow on the ground under the burning molotov cocktail.
 * The retail code itself fills a second vector with (0, 1, 0) that is never
 * read; the store is kept.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

extern int D_L03_00350634;      /* texture of the glow */
extern const VEC3 G_UpVector;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void *DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void ArenaMolotovCocktail_DrawSplotch__FP4Moby(Moby *self)
{
    VEC3 pos;
    VEC3 up;                    /* set but not passed on: the card uses G_UpVector */
    unsigned int material;

    CopyVec3(&pos, &self->pos);
    pos.y += 0.2f;
    SetVec3(&up, 0.0f, 1.0f, 0.0f);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, D_L03_00350634, 0, 0, 1, 0, 0, 1, 6, 0);
    DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(&pos, &G_UpVector, material, 2.0f, 2.0f, 0xFF006699);
}
