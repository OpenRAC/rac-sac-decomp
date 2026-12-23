/* sceScfGetLanguage -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the language setting: a stored byte on the newer hardware check,
 * otherwise a field of the OSD configuration word chosen by its version bits.
 */

extern void GetOsdConfigParam(unsigned int *config);
extern int func_FE_0D4AC8(void);
extern unsigned char D_FE_0010C60C;

int sceScfGetLanguage(void)
{
    unsigned int config;
    int language;

    GetOsdConfigParam(&config);
    if (func_FE_0D4AC8()) {
        language = D_FE_0010C60C;
    } else {
        GetOsdConfigParam(&config);
        if (((config >> 13) & 7) == 0) {
            language = (config >> 4) & 1;
        } else {
            language = (config >> 16) & 0x1F;
        }
    }
    return language;
}
