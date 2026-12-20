/* func_L01_011120 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a float offset to the Y-like field at +0x14 of each entry in a
 * window of a 0x30-byte record table; the window starts at a counter and
 * runs for a second counter's worth of entries, wrapping every 128.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_007B80.c.
 */

extern char D_L01_002D5BA0[];

void func_L01_011120(float f12)
{
    char *base = D_L01_002D5BA0;
    char *table;
    int i = *(int *)(base + 0x1CB0);
    int n = *(int *)(base + 0x1CB4);
    int end = i + n;

    if (i < end) {
        table = base + 0x4B0;
        for (; i < end; i++) {
            float *f = (float *)(table + (i & 0x7F) * 0x30 + 0x14);

            *f = *f + f12;
        }
    }
}
