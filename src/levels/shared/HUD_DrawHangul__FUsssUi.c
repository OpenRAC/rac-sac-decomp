/* HUD_DrawHangul__FUsssUi -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a Korean character from its parts: the first consonant, the vowel and the last
 * consonant. Returns its width, or zero when the character is not Korean.
 */

struct AglTexture;
struct DrawObj;
extern unsigned char jamo_c1_to_index[];
extern unsigned char jamo_v_to_index[];
extern unsigned char jamo_c2_to_index[];
extern int hangul_to_jamo__FUsPUc(unsigned short character, unsigned char *jamo);
extern struct AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int font);
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(struct AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

int HUD_DrawHangul__FUsssUi(unsigned short character, short x, short y, unsigned int color)
{
    unsigned char jamo[3];
    unsigned char c1Row;
    unsigned char vRow = 0xFF;
    unsigned char c2Row = 0xFF;
    unsigned int form;

    y += 2;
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
        return 0;
    }
    if (c1Row != 0xFF) {
        unsigned char index = jamo_c1_to_index[jamo[0]];
        unsigned char u = ((index & 1) << 7) + (c1Row << 4);
        unsigned char v = (index >> 1) << 4;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(1), x, y - 14, x + 16, y, u, v, u + 16, v + 16, color);
    }
    if (vRow != 0xFF) {
        unsigned char index = jamo_v_to_index[jamo[1]];
        unsigned char u = ((index & 7) << 5) + (vRow << 4);
        unsigned char v = ((index >> 3) << 4) - 96;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(1), x, y - 14, x + 16, y, u, v, u + 16, v + 16, color);
    }
    if (c2Row != 0xFF) {
        unsigned char index = jamo_c2_to_index[jamo[2]];
        unsigned char u = (index & 15) << 4;
        unsigned char v = (index & 0xF0) - 48;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(1), x, y - 14, x + 16, y, u, v, u + 16, v + 16, color);
    }
    return 16;
}
