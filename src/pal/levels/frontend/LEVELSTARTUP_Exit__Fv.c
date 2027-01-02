/* LEVELSTARTUP_Exit__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves the start of the front end. The European release closes its language choice screen
 * here; the USA one has nothing to do.
 */

extern void SCRN_CHOOSELANG_Exit__Fv(void);

void LEVELSTARTUP_Exit__Fv(void)
{
    SCRN_CHOOSELANG_Exit__Fv();
}
