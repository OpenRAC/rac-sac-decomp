/* MEMCARDCLIENT_GetLastOperation__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the last operation of the current client, or 0 without one.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/16_multiplayer_01/LEVEL_16_10FDE0.c.
 */

extern char *D_FE_00108AC8;

int MEMCARDCLIENT_GetLastOperation__Fv(void)
{
    char *p = D_FE_00108AC8;
    if (p != 0)
        return *(int *)(p + 0xDC);
    return 0;
}
