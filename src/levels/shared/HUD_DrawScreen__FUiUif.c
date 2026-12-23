/* HUD_DrawScreen__FUiUif -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every sprite of one list from the loaded sprite bank at the origin
 * with unit scale, using the given color and rotation. A nonnegative global
 * override replaces the requested list number. Nothing is drawn when no bank
 * is loaded, the bank's list flag is clear or the list number is out of
 * range. The retail code reads and tests the layout flag again before each
 * field that depends on it.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0AEAA8.c.
 */

extern char *D_FE_000FB47C;
extern unsigned char D_FE_000FB461;
extern int HUD_DebugScreenId;
extern void HUD_DrawWidget3d__FUiUciifffUif(int id, int flags, int x, int y, float scale_x, float scale_y, float depth, unsigned int color, float angle);

static __inline__ void DrawAtOrigin(int id, unsigned int color, float angle)
{
    HUD_DrawWidget3d__FUiUciifffUif(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, angle);
}

void HUD_DrawScreen__FUiUif(int list, unsigned int color, float angle)
{
    char *bank;
    int *p;
    unsigned int i;
    unsigned int n;
    unsigned int flag;
    unsigned int count;
    unsigned int skip;

    bank = D_FE_000FB47C;
    if (bank == 0) {
        return;
    }
    flag = *(unsigned int *)(bank + 4) & 1;
    D_FE_000FB461 = flag;
    if (HUD_DebugScreenId != -1) {
        list = HUD_DebugScreenId;
    }
    if (*(unsigned int *)(bank + 4) & 2) {
        p = (int *)(bank + 0x10);
        if (D_FE_000FB461) {
            p = (int *)(bank + 0x14);
        }
        count = *p++;
        if (list < count) {
            p = (int *)p[list];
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
            n = *p++;
            for (i = 0; i < n; i++) {
                DrawAtOrigin(p[i], color, angle);
            }
        }
    }
}
