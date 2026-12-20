/* MEMCARDCLIENT_GetLastOperationUtilityStatus__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns -1 while the memory card is busy; otherwise returns the status word
 * stored at offset 0xD8 of the utility object held in the global pointer.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_132CA8.c.
 */

extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int flag);
extern char *D_FE_00108AC8;

int MEMCARDCLIENT_GetLastOperationUtilityStatus__Fv(void)
{
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(1) == 0) {
        return *(int *)(D_FE_00108AC8 + 0xD8);
    }
    return -1;
}
