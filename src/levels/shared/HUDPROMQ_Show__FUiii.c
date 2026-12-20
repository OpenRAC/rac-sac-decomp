/* HUDPROMQ_Show__FUiii -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the bounding box of a HUD element and, when it is valid, shows the
 * promo-queue entry centred on that box.
 */

typedef struct HUD_Box {
    char pad_00[0x10];          /* 0x00 bounding box, filled by HUD_GetBoundingBox */
} HUD_Box;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_Box *box, float scale);
extern int GetCenterX__17HUD_BoundingBox16(HUD_Box *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_Box *box);
extern void HUDPROMQ_Show__Fiiii(int x, int y, int p1, int p2);

void HUDPROMQ_Show__FUiii(unsigned int id, int p1, int p2)
{
    HUD_Box box;
    int cx;
    int cy;

    if (HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(id, &box, 0.0f)) {
        cx = GetCenterX__17HUD_BoundingBox16(&box);
        cy = GetCenterY__17HUD_BoundingBox16(&box);
        HUDPROMQ_Show__Fiiii(cx, cy, p1, p2);
    }
}
