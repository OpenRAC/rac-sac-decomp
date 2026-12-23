/* sceScfGetAspect -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the screen aspect setting: a stored byte on the newer hardware check,
 * otherwise two bits of the OSD configuration word.
 */

extern void GetOsdConfigParam(unsigned int *config);
extern int func_FE_0D4AC8(void);
extern unsigned char D_FE_0010C60A;

int sceScfGetAspect(void)
{
    unsigned int config;

    if (func_FE_0D4AC8()) {
        return D_FE_0010C60A;
    }
    GetOsdConfigParam(&config);
    return (config >> 1) & 3;
}
