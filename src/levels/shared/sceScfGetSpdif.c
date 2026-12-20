/* sceScfGetSpdif -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the SPDIF setting: a stored byte on the newer hardware check,
 * otherwise the low bit of the OSD configuration word.
 *
 * Adapted from rac5-sm-decomp src/boot/sceScfGetTimeZone.c.
 */

extern int func_FE_0D4AC8(void);
extern void GetOsdConfigParam(int *config);
extern unsigned char D_FE_0010C60D;

int sceScfGetSpdif(void)
{
    int config;

    if (func_FE_0D4AC8() == 0) {
        GetOsdConfigParam(&config);
        return config & 1;
    }
    return D_FE_0010C60D;
}
