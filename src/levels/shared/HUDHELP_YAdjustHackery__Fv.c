/* HUDHELP_YAdjustHackery__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how far the help window moves down: the requested offset, or enough
 * to clear the boss bar.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

extern unsigned int D_L01_0025CBB4;
extern int D_L01_0025CBB8;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern unsigned int HUDBOSSBAR_IsShowing__Fv(void);

int HUDHELP_YAdjustHackery__Fv(void)
{
    HUD_BoundingBox16 normal;
    HUD_BoundingBox16 lowered;

    if (D_L01_0025CBB4 != 0) {
        return D_L01_0025CBB8;
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x4B, &normal, 0.0f);
    if (!HUDBOSSBAR_IsShowing__Fv()) {
        return 0;
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x4A, &lowered, 0.0f);
    return lowered.bottom - normal.bottom;
}
