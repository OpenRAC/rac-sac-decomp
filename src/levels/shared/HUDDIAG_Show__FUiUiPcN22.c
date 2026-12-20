/* HUDDIAG_Show__FUiUiPcN22 -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a diagnostic label at the centre of a HUD element's bounding box,
 * if the element exists.
 */

typedef struct HUDBox {
    char pad_00[0x10];
} HUDBox;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUDBox *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(HUDBox *box);
extern int GetCenterY__17HUD_BoundingBox16(HUDBox *box);
extern void HUDDIAG_Show__FUiiiPcN23(unsigned int id, int x, int y, char *text, char *a4, char *a5);

void HUDDIAG_Show__FUiUiPcN22(unsigned int a0, unsigned int a1, char *a2, char *a3, char *a4)
{
    HUDBox box;

    if (HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(a1, &box, 0.0f)) {
        int x = GetCenterX__17HUD_BoundingBox16(&box);
        int y = GetCenterY__17HUD_BoundingBox16(&box);
        HUDDIAG_Show__FUiiiPcN23(a0, x, y, a2, a3, a4);
    }
}
