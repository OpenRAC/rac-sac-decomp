/* HUD_PromptDrawBrackets__FR17HUD_BoundingBox16Us -- 1212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the brackets on both sides of a prompt: a single piece for one line of text,
 * else a top, a bottom and as many middle pieces as the lines in between need.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y,
    float scaleX, float scaleY, float angle, unsigned int color, float time);

/* One bracket piece on the left side, offset from the middle of the box. */
static __inline__ void DrawLeftBracket(HUD_BoundingBox16 *box, unsigned int widget, int dx, int dy)
{
    int y = GetCenterY__17HUD_BoundingBox16(box) + dy;

    HUD_DrawWidget3d__FUiUciifffUif(widget, 1, box->left + dx, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

/* One bracket piece on the right side, offset from the middle of the box. */
static __inline__ void DrawRightBracket(HUD_BoundingBox16 *box, unsigned int widget, int dx, int dy)
{
    int y = GetCenterY__17HUD_BoundingBox16(box) + dy;

    HUD_DrawWidget3d__FUiUciifffUif(widget, 1, box->right + dx, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void HUD_PromptDrawBrackets__FR17HUD_BoundingBox16Us(HUD_BoundingBox16 *box, unsigned short lines)
{
    switch (lines) {
    case 1:
        DrawLeftBracket(box, 0x380, 0, 0);
        DrawRightBracket(box, 0x381, 0, 0);
        break;
    case 2:
        DrawLeftBracket(box, 0x34C, 0, -8);
        DrawLeftBracket(box, 0x348, 0, 8);
        DrawRightBracket(box, 0x34D, 0, -8);
        DrawRightBracket(box, 0x349, 0, 8);
        break;
    case 3:
        DrawLeftBracket(box, 0x34C, 0, -16);
        DrawLeftBracket(box, 0x34A, -3, 0);
        DrawLeftBracket(box, 0x348, 0, 16);
        DrawRightBracket(box, 0x34D, 0, -16);
        DrawRightBracket(box, 0x34B, 2, 0);
        DrawRightBracket(box, 0x349, 0, 16);
        break;
    case 4:
        DrawLeftBracket(box, 0x34C, 0, -24);
        DrawLeftBracket(box, 0x34A, -3, -8);
        DrawLeftBracket(box, 0x34A, -3, 8);
        DrawLeftBracket(box, 0x348, 0, 24);
        DrawRightBracket(box, 0x34D, 0, -24);
        DrawRightBracket(box, 0x34B, 2, -8);
        DrawRightBracket(box, 0x34B, 2, 8);
        DrawRightBracket(box, 0x349, 0, 24);
        break;
    }
}
