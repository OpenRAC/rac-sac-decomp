/* ThermOpticGlasses_DrawShadesFrame__Ff -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the frame of the glasses over the whole screen: one texture mirrored
 * into the four quadrants, tinted and faded by the given alpha.
 */

typedef struct AglTexture {
    char pad_00[0x34];              /* 0x00 */
    unsigned short width;           /* 0x34 */
    unsigned short height;          /* 0x36 */
} AglTexture;

#define SHADES_TEXTURE 0xBCC8CF3E

extern AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int hash);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture,
    short x0, short y0, short x1, short y1,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1,
    unsigned int color);

void ThermOpticGlasses_DrawShadesFrame__Ff(float alpha)
{
    unsigned short width = GetTextureIDUseTxtName__14DrawObjManagerUi(SHADES_TEXTURE)->width;
    unsigned short height = GetTextureIDUseTxtName__14DrawObjManagerUi(SHADES_TEXTURE)->height;
    unsigned int color = ((int)(alpha * 255.0f) << 24) | 0x110099;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        GetTextureIDUseTxtName__14DrawObjManagerUi(SHADES_TEXTURE),
        0, 0, 240, 136, 1, 0, width, height, color);
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        GetTextureIDUseTxtName__14DrawObjManagerUi(SHADES_TEXTURE),
        0, 136, 240, 272, 1, height, width, 0, color);
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        GetTextureIDUseTxtName__14DrawObjManagerUi(SHADES_TEXTURE),
        240, 0, 480, 136, width, 0, 1, height, color);
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        GetTextureIDUseTxtName__14DrawObjManagerUi(SHADES_TEXTURE),
        240, 136, 480, 272, width, height, 1, 0, color);
}
