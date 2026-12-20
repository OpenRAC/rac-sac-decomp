/* MEMCARDCLIENT_MemcardToGameOkToProceed__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the memory card to game transfer may proceed. When the
 * card is busy, a pending flag in the client state is consumed and reported.
 * Returns 1 when the transfer may proceed, 0 otherwise.
 */

extern char *D_FE_00108AC8;
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);

int MEMCARDCLIENT_MemcardToGameOkToProceed__Fv(void)
{
    if (D_FE_00108AC8 == 0) {
        return 0;
    }
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(0) == 0) {
        return 1;
    }
    if (*(unsigned char *)(D_FE_00108AC8 + 0x115) == 0) {
        return 0;
    }
    *(unsigned char *)(D_FE_00108AC8 + 0x115) = 0;
    return 1;
}
