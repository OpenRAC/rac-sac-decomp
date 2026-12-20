/* MEMCARDCLIENT_GetLastIdOperationUtilityStatus__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns -1 while the memory card is busy; otherwise returns the status
 * word stored in the memory card client record.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_132CA8.c.
 */

extern char *D_FE_00108AC8;

int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);

int MEMCARDCLIENT_GetLastIdOperationUtilityStatus__Fv(void)
{
    int busy = MEMCARDCLIENT_MemcardIsBusy__Fb(1);

    if (busy == 0)
        return *(int *)(D_FE_00108AC8 + 0xE8);
    return -1;
}
