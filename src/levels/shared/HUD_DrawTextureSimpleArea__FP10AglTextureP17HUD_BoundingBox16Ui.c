/* HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a texture over a box and returns the draw object.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

struct AglTexture;
struct DrawObj;

extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(struct AglTexture *texture, short x0, short y0, short x1, short y1, unsigned int color);

struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(struct AglTexture *texture, HUD_BoundingBox16 *box, unsigned int color)
{
    return HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(texture, box->left, box->top, box->right, box->bottom, color);
}
