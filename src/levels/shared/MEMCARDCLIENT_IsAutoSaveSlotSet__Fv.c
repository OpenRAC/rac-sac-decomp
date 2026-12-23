/* MEMCARDCLIENT_IsAutoSaveSlotSet__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when the current client has a slot number that is not negative.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1337E8.c.
 */

extern char D_FE_00108AC8[];
int MEMCARDCLIENT_IsAutoSaveSlotSet__Fv(void)
{
    char *p = *(char **)D_FE_00108AC8;
    int n;
    if (p == 0)
        return 0;
    n = ~*(int *)(p + 0x110);
    if (n < 0)
        return 1;
    return 0;
}
