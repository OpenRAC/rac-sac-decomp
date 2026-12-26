/* HUD_DrawIconSimpleArea__FUissssUsUsUsUsUi -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the texture of an icon and draws a part of it between two corners.
 */

typedef struct AglTexture AglTexture;

extern unsigned int GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
    AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0,
    unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

void HUD_DrawIconSimpleArea__FUissssUsUsUsUsUi(
    unsigned int iconId, short x0, short y0, short x1, short y1, unsigned short u0,
    unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color)
{
    unsigned int texture = GetIconTextureID__14DrawObjManagerUi(iconId);

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        (AglTexture *)texture, x0, y0, x1, y1, u0, v0, u1, v1, color);
}
