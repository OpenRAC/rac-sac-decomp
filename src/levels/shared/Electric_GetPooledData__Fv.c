/* Electric_GetPooledData__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans a 64-entry pool of 0x3C-byte records for a free one (marker -2),
 * marks it in use (-1) and returns it, or returns null when none is free.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06DE88.c.
 */

extern char D_L03_003DDF60[];

char *Electric_GetPooledData__Fv(void)
{
    char *entry = D_L03_003DDF60;
    char *end = D_L03_003DDF60 + 3840;
    for (;;) {
        if ((signed char)entry[0x30] != -2) {
            entry += 0x3c;
            if (entry >= end) return 0;
            continue;
        }
        entry[0x30] = -1;
        return entry;
    }
}
