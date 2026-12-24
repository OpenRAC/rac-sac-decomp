/* HUD_DrawScreenS__FUiffUif -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every widget of a HUD screen at its own place with the given scale,
 * colour and time. The debug screen, when one is set, replaces the asked one.
 * The original tests the format flag three times in a row while it steps over
 * the header of a screen.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUD_DrawScreenXY__FUiiiUiUif.c.
 */

extern char *D_FE_000FB47C;
extern unsigned char D_FE_000FB461;
extern int HUD_DebugScreenId;
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y,
                                            float scaleX, float scaleY, float angle, unsigned int color, float time);

void HUD_DrawScreenS__FUiffUif(unsigned int screen, float scaleX, float scaleY, unsigned int color, float time)
{
    char *manager;
    int *p;
    unsigned int detailed;
    unsigned int count;
    unsigned int skip;
    unsigned int widgets;
    unsigned int i;

    manager = D_FE_000FB47C;
    if (manager == 0) {
        return;
    }
    detailed = *(unsigned int *)(manager + 4) & 1;
    D_FE_000FB461 = detailed;
    if (HUD_DebugScreenId != -1) {
        screen = HUD_DebugScreenId;
    }
    if (*(unsigned int *)(manager + 4) & 2) {
        p = (int *)(manager + 0x10);
        if (D_FE_000FB461) {
            p = (int *)(manager + 0x14);
        }
        count = *p++;
        if (screen < count) {
            p = (int *)p[screen];
            if (D_FE_000FB461) {
                p++;
            }
            if (D_FE_000FB461) {
                skip = *p++;
                p += skip;
            }
            if (D_FE_000FB461) {
                p++;
            }
            widgets = *p++;
            for (i = 0; i < widgets; i++) {
                HUD_DrawWidget3d__FUiUciifffUif(p[i], 0, 0, 0, scaleX, scaleY, 0.0f, color, time);
            }
        }
    }
}
