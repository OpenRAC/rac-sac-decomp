/* scePadStateIntToStr -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the name of a pad state (0..7) into a string; out-of-range values
 * write the fallback first character.
 *
 * Adapted from rac-sac-decomp src/levels/shared/scePadReqIntToStr.c.
 */

extern char *D_FE_0010A858[];
extern char D_FE_0013E370[];

extern char *strcpy(char *dst, const char *src);

void scePadStateIntToStr(unsigned int state, char *str)
{
    if (state < 8)
        strcpy(str, D_FE_0010A858[state]);
    else
        str[0] = D_FE_0013E370[0];
}
