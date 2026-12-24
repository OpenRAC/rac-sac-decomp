/* HUD_DrawIcon__FUissUsUsffUiUiUiUif -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the texture of an icon and draws it with a size, two scales, a colour
 * for each corner and a rotation.
 */

typedef struct AglTexture AglTexture;

extern unsigned int GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern void HUD_DrawTexture__FP10AglTexturessUsUsffUiUiUiUif(
    AglTexture *texture, short x, short y, unsigned short width, unsigned short height,
    float scaleX, float scaleY, unsigned int color0, unsigned int color1,
    unsigned int color2, unsigned int color3, float angle);

void HUD_DrawIcon__FUissUsUsffUiUiUiUif(
    unsigned int iconId, short x, short y, unsigned short width, unsigned short height,
    float scaleX, float scaleY, unsigned int color0, unsigned int color1,
    unsigned int color2, unsigned int color3, float angle)
{
    unsigned int texture = GetIconTextureID__14DrawObjManagerUi(iconId);

    HUD_DrawTexture__FP10AglTexturessUsUsffUiUiUiUif(
        (AglTexture *)texture, x, y, width, height, scaleX, scaleY, color0, color1, color2, color3, angle);
}
