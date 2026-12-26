/* MuzzleFlash_Render__FPC11MuzzleFlashPC4VEC3PC17MuzzleFlashParams -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a live muzzle flash as two rotated cards, the outer glow and the core.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct MuzzleFlash {
    int framesLeft;                         /* 0x00 */
    float angle0;                           /* 0x04 */
    float angle1;                           /* 0x08 */
    float angle2;                           /* 0x0C */
    float angle3;                           /* 0x10 */
    float size0;                            /* 0x14 */
    float size1;                            /* 0x18 */
    unsigned int color0;                    /* 0x1C */
    unsigned int color1;                    /* 0x20 */
} MuzzleFlash;

typedef struct MuzzleFlashParams {
    char pad_00[0x28];
    int unk_28;                             /* 0x28 */
} MuzzleFlashParams;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
struct DrawObj;
extern struct DrawObj *DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float f2, float f3, int c);

void MuzzleFlash_Render__FPC11MuzzleFlashPC4VEC3PC17MuzzleFlashParams(const MuzzleFlash *self, const VEC3 *pos, const MuzzleFlashParams *params)
{
    if (self->framesLeft > 0) {
        unsigned int material;

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[224], 0, 1, 1, 1, 0, 3, 10, 0);
        DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(pos, material, self->size0, self->size0, self->color0, self->angle0, self->angle1, params->unk_28);
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[224], 0, 1, 1, 1, 0, 3, 10, 0);
        DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(pos, material, self->size1, self->size1, self->color1, self->angle2, self->angle3, params->unk_28);
    }
}
