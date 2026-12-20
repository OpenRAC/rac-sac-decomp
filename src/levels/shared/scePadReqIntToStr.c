/* scePadReqIntToStr -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the name of a pad request state into a string.
 */

extern char *D_FE_0010A878[];
extern char D_FE_0013E370[];

extern char *strcpy(char *dst, const char *src);

void scePadReqIntToStr(unsigned int state, char *str)
{
    if (state < 4)
        strcpy(str, D_FE_0010A878[state]);
    else
        str[0] = D_FE_0013E370[0];
}
