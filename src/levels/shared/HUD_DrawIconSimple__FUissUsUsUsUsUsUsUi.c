/* HUD_DrawIconSimple__FUissUsUsUsUsUsUsUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the texture of an icon and draws a part of it at a position with a
 * given size.
 */

typedef struct AglTexture AglTexture;

extern unsigned int GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(
    AglTexture *texture, short x, short y, unsigned short width, unsigned short height,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1,
    unsigned int color);

void HUD_DrawIconSimple__FUissUsUsUsUsUsUsUi(
    unsigned int iconId, short x, short y, unsigned short width, unsigned short height,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1,
    unsigned int color)
{
    unsigned int texture = GetIconTextureID__14DrawObjManagerUi(iconId);

    HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(
        (AglTexture *)texture, x, y, width, height, u0, v0, u1, v1, color);
}
