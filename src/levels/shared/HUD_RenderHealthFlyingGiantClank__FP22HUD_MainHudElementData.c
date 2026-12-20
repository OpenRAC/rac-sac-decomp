/* HUD_RenderHealthFlyingGiantClank__FP22HUD_MainHudElementData -- 1000 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flying Giant Clank health bar: a framed bar filled in proportion to the
 * current health, a dark remainder when the maximum is below 100, and the
 * current/maximum numbers centred below it while a player is active.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B8598.c.
 */

typedef unsigned int u32;

typedef struct {
    short x;
    short pad_02;
    unsigned short y;
    short pad_06;
    unsigned short right;
    short pad_0a;
    unsigned short bottom;
    short pad_0e;
} UiRect;

typedef struct {
    char pad_00[0x18];
    u32 color;          /* 0x18 */
} HUD_MainHudElementData;

extern float HUD_g_CurrentHealth;
extern float HUD_g_CurrentMaxHealth;
typedef struct {
    char pad_000[0x278];
    float value;        /* 0x278 */
} Player;

extern Player *g_pActivePlayer;
extern int D_L01_0025CD1C;
extern char D_L01_0029FB70[];
extern char D_L01_0029FB68[];

extern void HUD_DrawScreen__FUiUif(u32 id, u32 color, float zero);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(u32 id, UiRect *box, float zero);
extern void HUD_DrawWidget3d__FUiUciifffUif(u32 id, unsigned char a, int b, int c, float sx, float sy, float z, u32 color, float w);
extern void HUD_DrawRectangleSimpleArea__FssssUi(short x, short y, short r, short b, u32 color);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x, short y, short r, short b, float sx, float sy,
    u32 c0, u32 c1, u32 c2, u32 c3, float zero);
extern float ceilf(float value);
extern int GetWidth__17HUD_BoundingBox16(UiRect *box);
extern int GetCenterX__17HUD_BoundingBox16(UiRect *box);
extern void HUD_FontSetColor__FUi(u32 color);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *text);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, char *text, float sx, float sy);
extern void HUD_FontPrintRight__FssPCc(short x, short y, char *text);
extern int sprintf(char *dst, const char *format, ...);

void HUD_RenderHealthFlyingGiantClank__FP22HUD_MainHudElementData(HUD_MainHudElementData *self)
{
    UiRect rect;
    char text[64];
    Player *player;
    int current;
    int total;
    int filled;
    float ratio;

    HUD_DrawScreen__FUiUif(0xB, 0xffffffffu, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x2F, &rect, 0.0f);
    HUD_DrawWidget3d__FUiUciifffUif(0x2F, 0, 0, 0, 1.0f, 1.0f, 0.0f, self->color, 0.0f);

    HUD_DrawRectangleSimpleArea__FssssUi((short)((unsigned short)rect.x - 1),
                 (short)(rect.y - 2),
                 (short)(rect.right + 1),
                 (short)(rect.bottom + 1), 0xa0202020u);
    HUD_DrawRectangleSimpleArea__FssssUi(rect.x, (short)rect.y, (short)rect.right,
                 (short)rect.bottom, 0xff000000u);

    current = (int)ceilf(HUD_g_CurrentHealth);
    total = (int)ceilf(HUD_g_CurrentMaxHealth);
    ratio = (float)(u32)current / (float)(u32)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = (int)(ratio * (float)(GetWidth__17HUD_BoundingBox16(&rect) - 2));
    if (HUD_g_CurrentHealth > 0.0f && filled < 2)
        filled = 2;

    HUD_DrawRectangleArea__FssssffUiUiUiUif((short)((unsigned short)rect.x + 1), (short)rect.y,
                 (short)((unsigned short)rect.x + filled), (short)rect.bottom,
                 1.0f, 1.0f,
                 0xff09a5d0u, 0xfffbd22du, 0xff09a5d0u, 0xfffbd22du, 0.0f);
    if (HUD_g_CurrentMaxHealth < 100.0f)
        HUD_DrawRectangleSimpleArea__FssssUi((short)((unsigned short)rect.x + filled),
                     (short)rect.y, (short)rect.right,
                     (short)rect.bottom, 0x20000000u);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x30, &rect, 0.0f);
    player = g_pActivePlayer;
    HUD_FontSetColor__FUi(self->color);
    if (player) {
        sprintf(text, D_L01_0029FB68, current, total);
        if (player->value >= 100.0f)
            HUD_FontPrintCenterScaled__FssPCcff((short)GetCenterX__17HUD_BoundingBox16(&rect), (short)rect.bottom,
                         text, 0.9f, 0.9f);
        else
            HUD_FontPrintCenter__FssPCc((short)GetCenterX__17HUD_BoundingBox16(&rect), (short)rect.bottom, text);
    }
    if (player) {
        sprintf(text, D_L01_0029FB70, D_L01_0025CD1C);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x31, &rect, 0.0f);
        HUD_FontPrintRight__FssPCc((short)rect.right, (short)rect.bottom, text);
    }
}
