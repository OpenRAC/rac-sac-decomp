/* CURSOR_Render__FPv -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cursor at its screen position, with its icon, scale, colour and opacity.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct Cursor {
    VEC2 screenPos;                 /* 0x00 */
    float worldPos[4];              /* 0x08 */
    float speed;                    /* 0x18 */
    float acceleration;             /* 0x1C */
    unsigned int icon;              /* 0x20 */
    float alpha;                    /* 0x24 */
    float scaleX;                   /* 0x28 */
    float scaleY;                   /* 0x2C */
    unsigned int color;             /* 0x30 */
    unsigned int context;           /* 0x34 */
} Cursor;

extern Cursor D_L01_0031C590;
extern void HUD_DrawIconSimple__FUissUsUsUi(unsigned int icon, short x, short y, unsigned short scaleX, unsigned short scaleY, unsigned int color);

void CURSOR_Render__FPv(void *data)
{
    unsigned short x;
    unsigned short y;
    unsigned short scaleX;
    unsigned short scaleY;
    unsigned int color;

    if (D_L01_0031C590.alpha == 0.0f) {
        return;
    }
    x = (int)(D_L01_0031C590.screenPos.x * 480.0f);
    y = (int)(D_L01_0031C590.screenPos.y * 272.0f);
    scaleX = (int)(D_L01_0031C590.scaleX * 16.0f);
    scaleY = (int)(D_L01_0031C590.scaleY * 16.0f);
    color = (D_L01_0031C590.color & 0xFFFFFF) | ((unsigned int)(D_L01_0031C590.alpha * 255.9f) << 24);
    HUD_DrawIconSimple__FUissUsUsUi(D_L01_0031C590.icon, x, y, scaleX, scaleY, color);
}
