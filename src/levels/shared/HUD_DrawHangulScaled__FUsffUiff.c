/* HUD_DrawHangulScaled__FUsffUiff -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a Korean character from its parts at a given scale: the first consonant, the vowel
 * and the last consonant. Returns its width, or zero when the character is not Korean.
 */

struct AglTexture;
extern unsigned char jamo_c1_to_index[];
extern unsigned char jamo_v_to_index[];
extern unsigned char jamo_c2_to_index[];
extern unsigned int hangul_to_jamo__FUsPUc(unsigned short character, unsigned char *jamo);
extern struct AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int font);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(struct AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

float HUD_DrawHangulScaled__FUsffUiff(unsigned short character, float x, float y, unsigned int color, float scaleX, float scaleY)
{
    unsigned char jamo[3];
    unsigned char c1Row;
    unsigned char vRow = 0xFF;
    unsigned char c2Row = 0xFF;
    unsigned int form;
    float drop;
    float height;
    float width;

    form = hangul_to_jamo__FUsPUc(character, jamo);
    switch (form) {
    case 1:
        c1Row = 0;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        c1Row = form - 3;
        vRow = 0;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        c1Row = form - 11;
        vRow = 1;
        c2Row = 0;
        break;
    default:
        return 0.0f;
    }
    width = scaleX * 16.0f;
    height = scaleY * 16.0f;
    drop = scaleY * 2.0f;
    y += drop;
    if (c1Row != 0xFF) {
        unsigned char index = jamo_c1_to_index[jamo[0]];
        unsigned char u = ((index & 1) << 7) + (c1Row << 4);
        unsigned char v = (index >> 1) << 4;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(1), x, y - height + drop, x + width, y, u, v, u + 16, v + 16, color);
    }
    if (vRow != 0xFF) {
        unsigned char index = jamo_v_to_index[jamo[1]];
        unsigned char u = ((index & 7) << 5) + (vRow << 4);
        unsigned char v = ((index >> 3) << 4) - 96;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(1), x, y - height + drop, x + width, y, u, v, u + 16, v + 16, color);
    }
    if (c2Row != 0xFF) {
        unsigned char index = jamo_c2_to_index[jamo[2]];
        unsigned char u = (index & 15) << 4;
        unsigned char v = (index & 0xF0) - 48;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(1), x, y - height + drop, x + width, y, u, v, u + 16, v + 16, color);
    }
    return width;
}
