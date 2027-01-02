/* RENDEREFFECT_ReplayText__Fv -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the two fading captions of the replay mode, chosen by level. The
 * second one shows a random number that is picked once.
 */

typedef struct {
    char pad_00[0x589];
    unsigned char unk_589;      /* 0x589 */
    char pad_58A[0x1E];
    unsigned char unk_5A8;      /* 0x5A8 */
} GlobalVars;

extern int G_levelId;
extern GlobalVars *pGV;
extern float D_L01_00255080;
extern int D_L01_0031C698;
extern int D_L01_0031C69C;

extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern int rand(void);

static __inline__ float Fade(float time)
{
    return 1.0f - time / 6.0f;
}

static __inline__ int Random(int range)
{
    return rand() % range;
}

void RENDEREFFECT_ReplayText__Fv(void)
{
    char text[256];
    int title = 0x7C3;
    int caption = 0x7C4;

    switch (G_levelId) {
    case 3:
    case 9:
    case 14:
    case 21:
    case 25:
        title = 0xA81;
        caption = 0xA82;
        break;
    case 4:
        if (pGV->unk_589) {
            break;
        }
    case 20:
    case 28:
        title = 0xA85;
        caption = 0xA86;
        break;
    case 11:
        if (pGV->unk_5A8 != 1) {
            break;
        }
    case 5:
    case 18:
    case 23:
    case 27:
        title = 0xA83;
        caption = 0xA84;
        break;
    }
    HUD_FontSetColor__FUi(((int)(Fade(D_L01_00255080) * 255.0f) << 24) | 0x7FFF);
    HUD_SetUseEncodedTextColorTo__Fb(0);
    sprintf(text, GetStr__Fi(title), G_levelId);
    HUD_FontPrintCenter__FssPCc(0xF0, 0x7E, text);
    if (D_L01_0031C69C == 0) {
        D_L01_0031C698 = Random(45) + 5;
        D_L01_0031C69C = 1;
    }
    sprintf(text, GetStr__Fi(caption), D_L01_0031C698);
    HUD_FontPrintCenter__FssPCc(0xF0, 0x92, text);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_SetUseEncodedTextColorTo__Fb(1);
}
