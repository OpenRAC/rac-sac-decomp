/* MEMCARDCLIENT_GetNextRequestId__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the next memory card request id, or -1 when no client is set up
 * or the memory card is busy. The id wraps back to 0 past -1.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_133128.c.
 */

struct MemcardRequest {
    char pad_00[0xE0];
    int id_E0;
};

extern struct MemcardRequest *D_FE_00108AC8;
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int flag);

unsigned int MEMCARDCLIENT_GetNextRequestId__Fv(void)
{
    int slot;

    if (D_FE_00108AC8 == 0)
        return 0xFFFFFFFFu;
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(1) != 0)
        return 0xFFFFFFFFu;
    slot = D_FE_00108AC8->id_E0 + 1;
    if (slot == -1)
        slot = 0;
    return slot;
}
